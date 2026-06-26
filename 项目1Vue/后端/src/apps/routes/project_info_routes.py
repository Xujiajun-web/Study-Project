from __future__ import annotations

from datetime import datetime
from io import BytesIO
from logging import getLogger

from flask import jsonify, request, send_file
from openpyxl import Workbook

from apps import DDetBlueprint
from db.services.project_info_service import ProjectInfoService

logger = getLogger(__name__)

project_info_bp = DDetBlueprint("project_info", __name__, url_prefix="/ProjectInfo")


def _build_query_filters():
    return {
        "prj_name": request.args.get("prjName"),
        "prj_code": request.args.get("prjCode"),
        "manager": request.args.get("manager"),
        "prj_status": request.args.get("prjStatus"),
        "prj_type": request.args.get("prjType"),
        "create_by": request.args.get("createBy"),
        "money_min": request.args.get("moneyMin"),
        "money_max": request.args.get("moneyMax"),
    }


@project_info_bp.route("/list", methods=["GET"])
def list_project_info():
    try:
        result = ProjectInfoService.get_project_list(
            **_build_query_filters(),
            page_num=request.args.get("pageNum", default=1, type=int),
            page_size=request.args.get("pageSize", default=20, type=int),
        )
        return jsonify(result)
    except ValueError as exc:
        return jsonify(
            {
                "code": 400,
                "msg": str(exc),
                "data": {"data": [], "pageSize": 20, "pageNum": 1, "total": 0},
            }
        )
    except Exception as exc:
        logger.exception("Failed to query project_info")
        return jsonify(
            {
                "code": 500,
                "msg": str(exc),
                "data": {"data": [], "pageSize": 20, "pageNum": 1, "total": 0},
            }
        )


@project_info_bp.route("/checkCode", methods=["GET"])
def check_project_code():
    try:
        project_id = request.args.get("id", type=int)
        project_code = request.args.get("prjCode")
        available = ProjectInfoService.is_project_code_available(project_code, exclude_id=project_id)
        return jsonify({"code": 200, "msg": "success", "data": available})
    except ValueError as exc:
        return jsonify({"code": 400, "msg": str(exc), "data": False})
    except Exception as exc:
        logger.exception("Failed to check project code")
        return jsonify({"code": 500, "msg": str(exc), "data": False})


@project_info_bp.route("/add", methods=["POST"])
def add_project_info():
    try:
        result = ProjectInfoService.create_project(request.get_json(silent=True) or {})
        return jsonify(result)
    except ValueError as exc:
        return jsonify({"code": 400, "msg": str(exc), "data": None})
    except Exception as exc:
        logger.exception("Failed to add project_info")
        return jsonify({"code": 500, "msg": str(exc), "data": None})


@project_info_bp.route("/update", methods=["POST"])
def update_project_info():
    try:
        data = request.get_json(silent=True) or {}
        project_id = data.get("id")
        if not project_id:
            return jsonify({"code": 400, "msg": "id is required", "data": None})
        result = ProjectInfoService.update_project(int(project_id), data)
        return jsonify(result)
    except ValueError as exc:
        return jsonify({"code": 400, "msg": str(exc), "data": None})
    except Exception as exc:
        logger.exception("Failed to update project_info")
        return jsonify({"code": 500, "msg": str(exc), "data": None})


@project_info_bp.route("/delete", methods=["POST"])
def delete_project_info():
    try:
        payload = request.get_json(silent=True)
        if isinstance(payload, list):
            ids = [int(item) for item in payload]
        elif payload is None:
            ids = []
        else:
            ids = [int(payload)]
        result = ProjectInfoService.delete_projects(ids)
        return jsonify(result)
    except Exception as exc:
        logger.exception("Failed to delete project_info")
        return jsonify({"code": 500, "msg": str(exc), "data": 0})


@project_info_bp.route("/export", methods=["GET"])
def export_project_info():
    try:
        ids_param = request.args.get("ids", "").strip()
        ids = [int(item) for item in ids_param.split(",") if item.strip()] if ids_param else None

        rows = ProjectInfoService.list_projects_for_export(ids=ids, **_build_query_filters())

        workbook = Workbook()
        sheet = workbook.active
        sheet.title = "ProjectInfo"
        sheet.append(
            [
                "ID",
                "Project Name",
                "Project Code",
                "Project Type",
                "Project Status",
                "Project Description",
                "Start Date",
                "End Date",
                "Manager",
                "Money",
                "Remark",
                "Create By",
                "Update By",
                "Create Time",
                "Update Time",
            ]
        )

        for row in rows:
            item = row.to_dict()
            sheet.append(
                [
                    item.get("id"),
                    item.get("prjName"),
                    item.get("prjCode"),
                    item.get("prjType"),
                    item.get("prjStatus"),
                    item.get("prjDesc"),
                    item.get("startDate"),
                    item.get("endDate"),
                    item.get("manager"),
                    item.get("money"),
                    item.get("remark"),
                    item.get("createBy"),
                    item.get("updateBy"),
                    item.get("createTime"),
                    item.get("updateTime"),
                ]
            )

        output = BytesIO()
        workbook.save(output)
        output.seek(0)

        return send_file(
            output,
            as_attachment=True,
            download_name=f"project_info_{datetime.now().strftime('%Y%m%d_%H%M%S')}.xlsx",
            mimetype="application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
        )
    except ValueError as exc:
        return jsonify({"code": 400, "msg": str(exc), "data": None})
    except Exception as exc:
        logger.exception("Failed to export project_info")
        return jsonify({"code": 500, "msg": str(exc), "data": None})
