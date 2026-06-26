<template>
  <div class="app-container">
    <el-card shadow="always">
      <el-form :model="queryParams" :inline="true" label-width="80px">
        <el-form-item label="项目名称" prop="prjName">
          <el-input
            v-model="queryParams.prjName"
            placeholder="请输入项目名称"
            clearable
            size="small"
            style="width: 220px"
            @keyup.enter="handleQuery"
          />
        </el-form-item>
        <el-form-item label="项目编号" prop="prjCode">
          <el-input
            v-model="queryParams.prjCode"
            placeholder="请输入项目编号"
            clearable
            size="small"
            style="width: 220px"
            @keyup.enter="handleQuery"
          />
        </el-form-item>
        <el-form-item label="项目经理" prop="manager">
          <el-input
            v-model="queryParams.manager"
            placeholder="请输入项目经理"
            clearable
            size="small"
            style="width: 220px"
            @keyup.enter="handleQuery"
          />
        </el-form-item>
        <el-form-item label="项目状态" prop="prjStatus">
          <el-select
            v-model="queryParams.prjStatus"
            placeholder="请选择项目状态"
            clearable
            size="small"
            style="width: 220px"
          >
            <el-option
              v-for="item in projectStatusOptions"
              :key="item.value"
              :label="item.label"
              :value="item.value"
            />
          </el-select>
        </el-form-item>
        <el-form-item label="项目类型" prop="prjType">
          <el-input
            v-model="queryParams.prjType"
            placeholder="请输入项目类型"
            clearable
            size="small"
            style="width: 220px"
            @keyup.enter="handleQuery"
          />
        </el-form-item>
        <el-form-item label="创建人" prop="createBy">
          <el-input
            v-model="queryParams.createBy"
            placeholder="请输入创建人"
            clearable
            size="small"
            style="width: 220px"
            @keyup.enter="handleQuery"
          />
        </el-form-item>
        <el-form-item label="金额范围">
          <div class="money-range">
            <el-input
              v-model="queryParams.moneyMin"
              placeholder="最小金额"
              clearable
              size="small"
              @keyup.enter="handleQuery"
            />
            <span class="range-separator">-</span>
            <el-input
              v-model="queryParams.moneyMax"
              placeholder="最大金额"
              clearable
              size="small"
              @keyup.enter="handleQuery"
            />
          </div>
        </el-form-item>
        <el-form-item>
          <el-button type="primary" icon="el-icon-search" size="mini" @click="handleQuery">搜索</el-button>
          <el-button icon="el-icon-refresh" size="mini" @click="resetQuery">重置</el-button>
        </el-form-item>
      </el-form>

      <el-row :gutter="10" class="mb8">
        <el-col :span="1.5">
          <el-button type="primary" plain icon="el-icon-plus" size="mini" @click="onOpenAddModule">项目新增</el-button>
        </el-col>
        <el-col :span="1.5">
          <el-button
            type="danger"
            plain
            icon="el-icon-delete"
            size="mini"
            :disabled="multiple"
            @click="onTableRowDel"
          >
            删除
          </el-button>
        </el-col>
        <el-col :span="1.5">
          <el-button type="warning" plain icon="el-icon-download" size="mini" @click="handleExport">导出</el-button>
        </el-col>
      </el-row>

      <el-table v-loading="loading" :data="tableData" border stripe @selection-change="handleSelectionChange">
        <el-table-column type="selection" width="55" align="center" />
        <el-table-column label="ID" align="center" prop="id" width="80" />
        <el-table-column label="项目名称" align="center" prop="prjName" min-width="150" />
        <el-table-column label="项目编号" align="center" prop="prjCode" min-width="140" />
        <el-table-column label="项目类型" align="center" prop="prjType" width="100" />
        <el-table-column label="项目状态" align="center" prop="prjStatus" width="110">
          <template #default="scope">
            <el-tag :type="getProjectStatusTagType(scope.row.prjStatus)">
              {{ scope.row.prjStatus || "-" }}
            </el-tag>
          </template>
        </el-table-column>
        <el-table-column label="项目描述" align="center" prop="prjDesc" min-width="180" show-overflow-tooltip />
        <el-table-column label="开始时间" align="center" prop="startDate" width="170" />
        <el-table-column label="结束时间" align="center" prop="endDate" width="170" />
        <el-table-column label="项目经理" align="center" prop="manager" width="120" />
        <el-table-column label="项目金额" align="center" prop="money" width="120">
          <template #default="scope">
            {{ scope.row.money ?? "-" }}
          </template>
        </el-table-column>
        <el-table-column label="创建人" align="center" prop="createBy" width="120" />
        <el-table-column label="备注" align="center" prop="remark" min-width="160" show-overflow-tooltip />
        <el-table-column label="操作" align="center" class-name="small-padding fixed-width" width="190">
          <template #default="scope">
            <el-button size="mini" type="text" icon="el-icon-view" @click="onOpenDetailModule(scope.row)">
              具体详情
            </el-button>
            <el-button size="mini" type="text" icon="el-icon-edit" @click="onOpenEditModule(scope.row)">
              修改
            </el-button>
            <el-button size="mini" type="text" icon="el-icon-delete" @click="onTableRowDel(scope.row)">
              删除
            </el-button>
          </template>
        </el-table-column>
      </el-table>

      <div v-show="total > 0">
        <el-divider />
        <el-pagination
          background
          :total="total"
          :page-sizes="[10, 20, 30, 50]"
          :current-page="queryParams.pageNum"
          :page-size="queryParams.pageSize"
          layout="total, sizes, prev, pager, next, jumper"
          @size-change="handleSizeChange"
          @current-change="handleCurrentChange"
        />
      </div>
    </el-card>
    <EditModule ref="editModuleRef" :title="title" />
    <DetailModule ref="detailModuleRef" />
  </div>
</template>

<script lang="ts">
import { ref, toRefs, reactive, onMounted, getCurrentInstance, onUnmounted } from "vue";
import { ElMessageBox, ElMessage } from "element-plus";
import { listProjectInfo, delProjectInfo, exportProjectInfo } from "/@/api/research/project";
import EditModule from "./component/editModule.vue";
import DetailModule from "./component/detailModule.vue";
import { projectStatusOptions, getProjectStatusTagType } from "./projectStatus";

const defaultQueryParams = () => ({
  pageNum: 1,
  pageSize: 20,
  prjName: "",
  prjCode: "",
  manager: "",
  prjStatus: "",
  prjType: "",
  createBy: "",
  moneyMin: "",
  moneyMax: "",
});

export default {
  name: "ProjectInfo",
  components: { EditModule, DetailModule },
  setup() {
    const { proxy } = getCurrentInstance() as any;
    const editModuleRef = ref();
    const detailModuleRef = ref();
    const state = reactive({
      loading: false,
      ids: [] as number[],
      single: true,
      multiple: true,
      title: "",
      tableData: [] as any[],
      total: 0,
      queryParams: defaultQueryParams(),
    });

    const handleQuery = () => {
      state.loading = true;
      listProjectInfo(state.queryParams)
        .then((response) => {
          state.tableData = response.data?.data || [];
          state.total = response.data?.total || 0;
        })
        .catch(() => {
          ElMessage.error("查询失败");
        })
        .finally(() => {
          state.loading = false;
        });
    };

    const resetQuery = () => {
      state.queryParams = defaultQueryParams();
      handleQuery();
    };

    const handleCurrentChange = (val: number) => {
      state.queryParams.pageNum = val;
      handleQuery();
    };

    const handleSizeChange = (val: number) => {
      state.queryParams.pageSize = val;
      handleQuery();
    };

    const onOpenAddModule = () => {
      state.title = "新增项目";
      editModuleRef.value.openDialog({});
    };

    const onOpenEditModule = (row: Record<string, any>) => {
      state.title = "修改项目";
      editModuleRef.value.openDialog(row);
    };

    const onOpenDetailModule = (row: Record<string, any>) => {
      detailModuleRef.value.openDialog(row);
    };

    const onTableRowDel = (row?: Record<string, any>) => {
      const ids = row?.id ? [row.id] : state.ids;
      if (!ids.length) {
        ElMessage.warning("请先选择要删除的数据");
        return;
      }
      ElMessageBox.confirm(`是否确认删除项目编号为 ${ids.join(",")} 的数据项？`, "警告", {
        confirmButtonText: "确定",
        cancelButtonText: "取消",
        type: "warning",
      }).then(() => {
        delProjectInfo(ids).then(() => {
          ElMessage.success("删除成功");
          handleQuery();
        });
      });
    };

    const handleSelectionChange = (selection: any[]) => {
      state.ids = selection.map((item) => item.id);
      state.single = selection.length !== 1;
      state.multiple = !selection.length;
    };

    const handleExport = () => {
      const hasSelection = state.ids.length > 0;
      const message = hasSelection ? "是否确认导出当前勾选的科研项目数据？" : "是否确认导出当前查询结果中的全部科研项目数据？";

      ElMessageBox.confirm(message, "警告", {
        confirmButtonText: "确定",
        cancelButtonText: "取消",
        type: "warning",
      }).then(async () => {
        const blob = await exportProjectInfo(state.queryParams, state.ids);
        const url = window.URL.createObjectURL(blob);
        const link = document.createElement("a");
        link.href = url;
        link.download = `project_info_${new Date().getTime()}.xlsx`;
        document.body.appendChild(link);
        link.click();
        document.body.removeChild(link);
        window.URL.revokeObjectURL(url);
      });
    };

    onMounted(() => {
      handleQuery();
      proxy.mittBus.on("onEditProjectModule", handleQuery);
    });

    onUnmounted(() => {
      proxy.mittBus.off("onEditProjectModule");
    });

    return {
      projectStatusOptions,
      getProjectStatusTagType,
      detailModuleRef,
      editModuleRef,
      handleSelectionChange,
      handleExport,
      handleQuery,
      handleCurrentChange,
      handleSizeChange,
      resetQuery,
      onOpenAddModule,
      onOpenEditModule,
      onOpenDetailModule,
      onTableRowDel,
      ...toRefs(state),
    };
  },
};
</script>

<style scoped>
.app-container {
  padding: 20px;
}

.mb8 {
  margin-bottom: 8px;
}

.money-range {
  display: flex;
  align-items: center;
  gap: 8px;
  width: 320px;
}

.range-separator {
  color: var(--el-text-color-secondary);
}
</style>
