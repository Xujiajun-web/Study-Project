from __future__ import annotations

from datetime import datetime
from decimal import Decimal
from typing import Any, Optional

from pydantic import BaseModel, Field


class ProjectInfoBase(BaseModel):
    prjName: Optional[str] = Field(default=None, max_length=45)
    prjCode: Optional[str] = Field(default=None, max_length=100)
    prjType: Optional[str] = Field(default=None, max_length=45)
    prjStatus: Optional[str] = Field(default=None, max_length=45)
    prjDesc: Optional[str] = Field(default=None, max_length=245)
    startDate: Optional[datetime] = None
    endDate: Optional[datetime] = None
    manager: Optional[str] = Field(default=None, max_length=45)
    money: Optional[Decimal] = None
    remark: Optional[str] = Field(default=None, max_length=245)
    createBy: Optional[str] = Field(default=None, max_length=45)
    updateBy: Optional[str] = Field(default=None, max_length=45)


class ProjectInfoCreate(ProjectInfoBase):
    pass


class ProjectInfoUpdate(ProjectInfoBase):
    id: int


class ApiResponse(BaseModel):
    code: int
    msg: str
    data: Optional[Any] = None
