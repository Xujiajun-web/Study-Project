from __future__ import annotations

from datetime import datetime
from decimal import Decimal
from typing import Optional

from sqlalchemy import DateTime, DECIMAL, Integer, String
from sqlalchemy.orm import Mapped, mapped_column

from db.models.base import Base


class ProjectInfo(Base):
    __tablename__ = "project_info"
    __table_args__ = {"mysql_charset": "utf8mb3"}

    id: Mapped[int] = mapped_column("Id", Integer, primary_key=True, autoincrement=True)
    prj_name: Mapped[Optional[str]] = mapped_column("PrjName", String(45), nullable=True)
    prj_code: Mapped[Optional[str]] = mapped_column("PrjCode", String(100), nullable=True)
    prj_type: Mapped[Optional[str]] = mapped_column("PrjType", String(45), nullable=True)
    prj_status: Mapped[Optional[str]] = mapped_column("PrjStatus", String(45), nullable=True)
    prj_desc: Mapped[Optional[str]] = mapped_column("PrjDesc", String(245), nullable=True)
    start_date: Mapped[Optional[datetime]] = mapped_column("StartDate", DateTime, nullable=True)
    end_date: Mapped[Optional[datetime]] = mapped_column("EndDate", DateTime, nullable=True)
    manager: Mapped[Optional[str]] = mapped_column("Manager", String(45), nullable=True)
    money: Mapped[Optional[Decimal]] = mapped_column("Money", DECIMAL(10, 0), nullable=True)
    remark: Mapped[Optional[str]] = mapped_column("Remark", String(245), nullable=True)
    create_by: Mapped[Optional[str]] = mapped_column("CreateBy", String(45), nullable=True)
    update_by: Mapped[Optional[str]] = mapped_column("UpdateBy", String(45), nullable=True)
    create_time: Mapped[Optional[datetime]] = mapped_column("CreateTime", DateTime, nullable=True)
    update_time: Mapped[Optional[datetime]] = mapped_column("UpdateTime", DateTime, nullable=True)
    delete_time: Mapped[Optional[datetime]] = mapped_column("DeleteTime", DateTime, nullable=True)

    def to_dict(self) -> dict:
        return {
            "id": self.id,
            "prjName": self.prj_name,
            "prjCode": self.prj_code,
            "prjType": self.prj_type,
            "prjStatus": self.prj_status,
            "prjDesc": self.prj_desc,
            "startDate": self._format_dt(self.start_date),
            "endDate": self._format_dt(self.end_date),
            "manager": self.manager,
            "money": float(self.money) if self.money is not None else None,
            "remark": self.remark,
            "createBy": self.create_by,
            "updateBy": self.update_by,
            "createTime": self._format_dt(self.create_time),
            "updateTime": self._format_dt(self.update_time),
            "deleteTime": self._format_dt(self.delete_time),
        }

    @staticmethod
    def _format_dt(value: Optional[datetime]) -> Optional[str]:
        if value is None:
            return None
        return value.strftime("%Y-%m-%d %H:%M:%S")
