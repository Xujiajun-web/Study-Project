from __future__ import annotations

from datetime import datetime
from decimal import Decimal, InvalidOperation
from typing import Any, Dict, Optional

from sqlalchemy import func
from sqlalchemy.orm import Session

from db import engine
from db.models.project_info import ProjectInfo

PROJECT_STATUS_VALUES = {"正常", "暂停", "完成", "异常"}


class ProjectInfoService:
    @staticmethod
    def build_query(
        session: Session,
        prj_name: Optional[str] = None,
        prj_code: Optional[str] = None,
        manager: Optional[str] = None,
        prj_status: Optional[str] = None,
        prj_type: Optional[Any] = None,
        create_by: Optional[str] = None,
        money_min: Optional[Any] = None,
        money_max: Optional[Any] = None,
    ):
        query = session.query(ProjectInfo).filter(ProjectInfo.delete_time.is_(None))

        if prj_name:
            query = query.filter(ProjectInfo.prj_name.like(f"%{prj_name}%"))
        if prj_code:
            query = query.filter(ProjectInfo.prj_code.like(f"%{prj_code}%"))
        if manager:
            query = query.filter(ProjectInfo.manager.like(f"%{manager}%"))
        if prj_status:
            query = query.filter(ProjectInfo.prj_status == prj_status)

        project_type_filter = _normalize_text(prj_type)
        if project_type_filter:
            query = query.filter(ProjectInfo.prj_type.like(f"%{project_type_filter}%"))

        if create_by:
            query = query.filter(ProjectInfo.create_by.like(f"%{create_by}%"))

        min_amount = _parse_decimal_or_none(money_min)
        if min_amount is not None:
            query = query.filter(ProjectInfo.money >= min_amount)

        max_amount = _parse_decimal_or_none(money_max)
        if max_amount is not None:
            query = query.filter(ProjectInfo.money <= max_amount)

        return query

    @staticmethod
    def get_project_list(
        prj_name: Optional[str] = None,
        prj_code: Optional[str] = None,
        manager: Optional[str] = None,
        prj_status: Optional[str] = None,
        prj_type: Optional[Any] = None,
        create_by: Optional[str] = None,
        money_min: Optional[Any] = None,
        money_max: Optional[Any] = None,
        page_num: int = 1,
        page_size: int = 20,
    ) -> Dict[str, Any]:
        with Session(engine) as session:
            query = ProjectInfoService.build_query(
                session,
                prj_name,
                prj_code,
                manager,
                prj_status,
                prj_type,
                create_by,
                money_min,
                money_max,
            )

            total = query.count()
            rows = (
                query.order_by(ProjectInfo.id.desc())
                .offset((page_num - 1) * page_size)
                .limit(page_size)
                .all()
            )

            return {
                "code": 200,
                "msg": "success",
                "data": {
                    "data": [row.to_dict() for row in rows],
                    "pageSize": page_size,
                    "pageNum": page_num,
                    "total": total,
                },
            }

    @staticmethod
    def list_projects_for_export(
        ids: Optional[list[int]] = None,
        prj_name: Optional[str] = None,
        prj_code: Optional[str] = None,
        manager: Optional[str] = None,
        prj_status: Optional[str] = None,
        prj_type: Optional[Any] = None,
        create_by: Optional[str] = None,
        money_min: Optional[Any] = None,
        money_max: Optional[Any] = None,
    ) -> list[ProjectInfo]:
        with Session(engine) as session:
            query = ProjectInfoService.build_query(
                session,
                prj_name,
                prj_code,
                manager,
                prj_status,
                prj_type,
                create_by,
                money_min,
                money_max,
            )
            if ids:
                query = query.filter(ProjectInfo.id.in_(ids))
            return query.order_by(ProjectInfo.id.desc()).all()

    @staticmethod
    def is_project_code_available(project_code: Any, exclude_id: Optional[int] = None) -> bool:
        normalized_code = _normalize_text(project_code)
        if not normalized_code:
            raise ValueError("项目编号不能为空")

        with Session(engine) as session:
            query = session.query(ProjectInfo).filter(
                ProjectInfo.prj_code == normalized_code,
                ProjectInfo.delete_time.is_(None),
            )
            if exclude_id:
                query = query.filter(ProjectInfo.id != exclude_id)
            return query.first() is None

    @staticmethod
    def create_project(project_data: Dict[str, Any]) -> Dict[str, Any]:
        normalized = _validate_project_payload(project_data)

        with Session(engine) as session:
            _ensure_unique_prj_code(session, normalized["prjCode"])
            project = ProjectInfo(
                prj_name=normalized["prjName"],
                prj_code=normalized["prjCode"],
                prj_type=normalized["prjType"],
                prj_status=normalized["prjStatus"],
                prj_desc=normalized["prjDesc"],
                start_date=normalized["startDate"],
                end_date=normalized["endDate"],
                manager=normalized["manager"],
                money=normalized["money"],
                remark=normalized["remark"],
                create_by=normalized["createBy"],
                update_by=normalized["updateBy"],
                create_time=datetime.now(),
            )
            session.add(project)
            session.commit()
            return {"code": 200, "msg": "1", "data": None}

    @staticmethod
    def update_project(project_id: int, project_data: Dict[str, Any]) -> Dict[str, Any]:
        normalized = _validate_project_payload(project_data)

        with Session(engine) as session:
            project = (
                session.query(ProjectInfo)
                .filter(ProjectInfo.id == project_id, ProjectInfo.delete_time.is_(None))
                .first()
            )
            if not project:
                return {"code": 404, "msg": "project not found", "data": None}

            _ensure_unique_prj_code(session, normalized["prjCode"], exclude_id=project_id)

            project.prj_name = normalized["prjName"]
            project.prj_code = normalized["prjCode"]
            project.prj_type = normalized["prjType"]
            project.prj_status = normalized["prjStatus"]
            project.prj_desc = normalized["prjDesc"]
            project.start_date = normalized["startDate"]
            project.end_date = normalized["endDate"]
            project.manager = normalized["manager"]
            project.money = normalized["money"]
            project.remark = normalized["remark"]
            project.create_by = normalized["createBy"]
            project.update_by = normalized["updateBy"]
            project.update_time = datetime.now()

            session.commit()
            return {"code": 200, "msg": "1", "data": None}

    @staticmethod
    def delete_projects(ids: list[int]) -> Dict[str, Any]:
        if not ids:
            return {"code": 400, "msg": "ids is required", "data": 0}

        with Session(engine) as session:
            affected = (
                session.query(ProjectInfo)
                .filter(ProjectInfo.id.in_(ids), ProjectInfo.delete_time.is_(None))
                .update(
                    {
                        ProjectInfo.delete_time: func.now(),
                        ProjectInfo.update_time: func.now(),
                    },
                    synchronize_session=False,
                )
            )
            session.commit()
            return {"code": 200, "msg": "1", "data": affected}


def _validate_project_payload(project_data: Dict[str, Any]) -> Dict[str, Any]:
    prj_name = _normalize_text(project_data.get("prjName"))
    if not prj_name:
        raise ValueError("项目名称不能为空")

    prj_code = _normalize_text(project_data.get("prjCode"))
    if not prj_code:
        raise ValueError("项目编号不能为空")

    prj_status = _normalize_text(project_data.get("prjStatus"))
    if not prj_status:
        raise ValueError("项目状态不能为空")
    if prj_status not in PROJECT_STATUS_VALUES:
        raise ValueError("项目状态不合法")

    start_date = _parse_datetime(project_data.get("startDate"))
    end_date = _parse_datetime(project_data.get("endDate"))
    if start_date and end_date and start_date > end_date:
        raise ValueError("开始时间不能晚于结束时间")

    money = _parse_decimal_or_none(project_data.get("money"))
    if money is not None and money < 0:
        raise ValueError("项目金额不能小于0")

    return {
        "prjName": prj_name,
        "prjCode": prj_code,
        "prjType": _normalize_text(project_data.get("prjType")),
        "prjStatus": prj_status,
        "prjDesc": _normalize_text(project_data.get("prjDesc")),
        "startDate": start_date,
        "endDate": end_date,
        "manager": _normalize_text(project_data.get("manager")),
        "money": money,
        "remark": _normalize_text(project_data.get("remark")),
        "createBy": _normalize_text(project_data.get("createBy")),
        "updateBy": _normalize_text(project_data.get("updateBy")),
    }


def _ensure_unique_prj_code(session: Session, prj_code: str, exclude_id: Optional[int] = None) -> None:
    query = session.query(ProjectInfo).filter(
        ProjectInfo.prj_code == prj_code,
        ProjectInfo.delete_time.is_(None),
    )
    if exclude_id:
        query = query.filter(ProjectInfo.id != exclude_id)

    if query.first():
        raise ValueError("项目编号已存在")


def _normalize_text(value: Any) -> Optional[str]:
    if value is None:
        return None
    text = str(value).strip()
    return text or None


def _parse_datetime(value: Any) -> Optional[datetime]:
    if not value:
        return None
    if isinstance(value, datetime):
        return value

    for fmt in ("%Y-%m-%d %H:%M:%S", "%Y-%m-%dT%H:%M:%S", "%Y-%m-%d"):
        try:
            return datetime.strptime(str(value), fmt)
        except ValueError:
            continue
    return None


def _parse_decimal_or_none(value: Any) -> Optional[Decimal]:
    if value in (None, ""):
        return None
    try:
        return Decimal(str(value))
    except (InvalidOperation, ValueError):
        raise ValueError("项目金额格式不正确")
