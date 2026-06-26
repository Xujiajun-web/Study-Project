export const projectStatusOptions = [
  { label: "正常", value: "正常", tagType: "success" },
  { label: "暂停", value: "暂停", tagType: "warning" },
  { label: "完成", value: "完成", tagType: "primary" },
  { label: "异常", value: "异常", tagType: "danger" },
];

export function getProjectStatusTagType(status?: string) {
  return projectStatusOptions.find((item) => item.value === status)?.tagType || "info";
}
