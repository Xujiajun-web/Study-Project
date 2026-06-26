<template>
  <div class="project-detail-container">
    <el-dialog v-model="isShowDialog" title="项目详情" width="820px">
      <el-descriptions :column="2" border>
        <el-descriptions-item label="ID">{{ detailData.id || "-" }}</el-descriptions-item>
        <el-descriptions-item label="项目名称">{{ detailData.prjName || "-" }}</el-descriptions-item>
        <el-descriptions-item label="项目编号">{{ detailData.prjCode || "-" }}</el-descriptions-item>
        <el-descriptions-item label="项目类型">{{ detailData.prjType ?? "-" }}</el-descriptions-item>
        <el-descriptions-item label="项目状态">
          <el-tag :type="getProjectStatusTagType(detailData.prjStatus)">
            {{ detailData.prjStatus || "-" }}
          </el-tag>
        </el-descriptions-item>
        <el-descriptions-item label="项目经理">{{ detailData.manager || "-" }}</el-descriptions-item>
        <el-descriptions-item label="项目金额">{{ detailData.money ?? "-" }}</el-descriptions-item>
        <el-descriptions-item label="创建人">{{ detailData.createBy || "-" }}</el-descriptions-item>
        <el-descriptions-item label="开始时间">{{ detailData.startDate || "-" }}</el-descriptions-item>
        <el-descriptions-item label="结束时间">{{ detailData.endDate || "-" }}</el-descriptions-item>
        <el-descriptions-item label="创建时间">{{ detailData.createTime || "-" }}</el-descriptions-item>
        <el-descriptions-item label="更新时间">{{ detailData.updateTime || "-" }}</el-descriptions-item>
        <el-descriptions-item label="项目描述" :span="2">{{ detailData.prjDesc || "-" }}</el-descriptions-item>
        <el-descriptions-item label="备注" :span="2">{{ detailData.remark || "-" }}</el-descriptions-item>
      </el-descriptions>
      <template #footer>
        <el-button size="small" @click="isShowDialog = false">关闭</el-button>
      </template>
    </el-dialog>
  </div>
</template>

<script lang="ts">
import { reactive, toRefs } from "vue";
import { getProjectStatusTagType } from "../projectStatus";

const defaultDetail = () => ({
  id: 0,
  prjName: "",
  prjCode: "",
  prjType: "",
  prjStatus: "",
  prjDesc: "",
  startDate: "",
  endDate: "",
  manager: "",
  money: "",
  remark: "",
  createBy: "",
  updateBy: "",
  createTime: "",
  updateTime: "",
});

export default {
  name: "ProjectDetailModule",
  setup() {
    const state = reactive({
      isShowDialog: false,
      detailData: defaultDetail(),
    });

    const openDialog = (row: Record<string, any>) => {
      state.detailData = {
        ...defaultDetail(),
        ...row,
      };
      state.isShowDialog = true;
    };

    return {
      openDialog,
      getProjectStatusTagType,
      ...toRefs(state),
    };
  },
};
</script>
