import request from "/@/utils/request";

export function listProjectInfo(query: any) {
  return request({
    url: "/ProjectInfo/list",
    method: "get",
    params: query,
  });
}

export function checkProjectCode(params: { prjCode: string; id?: number }) {
  return request({
    url: "/ProjectInfo/checkCode",
    method: "get",
    params,
  });
}

export function addProjectInfo(data: any) {
  return request({
    url: "/ProjectInfo/add",
    method: "post",
    data,
  });
}

export function updateProjectInfo(data: any) {
  return request({
    url: "/ProjectInfo/update",
    method: "post",
    data,
  });
}

export function delProjectInfo(ids: number[]) {
  return request({
    url: "/ProjectInfo/delete",
    method: "post",
    data: ids,
  });
}

export function exportProjectInfo(query: any, ids?: number[]) {
  return request({
    url: "/ProjectInfo/export",
    method: "get",
    params: {
      ...query,
      ids: ids && ids.length ? ids.join(",") : undefined,
    },
    responseType: "blob",
  });
}
