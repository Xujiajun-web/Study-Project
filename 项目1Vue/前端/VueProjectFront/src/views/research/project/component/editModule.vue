<template>
  <div class="project-edit-container">
    <el-dialog v-model="isShowDialog" width="820px">
      <template #title>
        <div style="font-size: large" v-drag="['.project-edit-container .el-dialog', '.project-edit-container .el-dialog__header']">
          {{ title }}
        </div>
      </template>
      <el-form ref="ruleFormRef" :model="ruleForm" :rules="ruleRules" size="small" label-width="95px">
        <el-row :gutter="24">
          <el-col :span="12">
            <el-form-item label="项目名称" prop="prjName">
              <el-input v-model="ruleForm.prjName" maxlength="45" show-word-limit placeholder="请输入项目名称" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="项目编号" prop="prjCode">
              <el-input v-model="ruleForm.prjCode" maxlength="100" show-word-limit placeholder="请输入项目编号" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="项目类型" prop="prjType">
              <el-input v-model="ruleForm.prjType" maxlength="45" show-word-limit placeholder="请输入项目类型" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="项目状态" prop="prjStatus">
              <el-select v-model="ruleForm.prjStatus" placeholder="请选择项目状态" style="width: 100%">
                <el-option v-for="item in projectStatusOptions" :key="item.value" :label="item.label" :value="item.value" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="项目经理" prop="manager">
              <el-input v-model="ruleForm.manager" maxlength="45" show-word-limit placeholder="请输入项目经理" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="创建人" prop="createBy">
              <el-input v-model="ruleForm.createBy" maxlength="45" show-word-limit placeholder="请输入创建人" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="开始时间" prop="startDate">
              <el-date-picker
                v-model="ruleForm.startDate"
                type="date"
                format="YYYY-MM-DD"
                value-format="YYYY-MM-DD"
                placeholder="请选择开始时间"
                style="width: 100%"
              />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="结束时间" prop="endDate">
              <el-date-picker
                v-model="ruleForm.endDate"
                type="date"
                format="YYYY-MM-DD"
                value-format="YYYY-MM-DD"
                placeholder="请选择结束时间"
                style="width: 100%"
              />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="项目金额" prop="money">
              <el-input v-model="ruleForm.money" type="number" min="0" placeholder="请输入项目金额" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="更新人" prop="updateBy">
              <el-input v-model="ruleForm.updateBy" maxlength="45" show-word-limit placeholder="请输入更新人" />
            </el-form-item>
          </el-col>
          <el-col :span="24">
            <el-form-item label="项目描述" prop="prjDesc">
              <el-input
                v-model="ruleForm.prjDesc"
                type="textarea"
                :rows="3"
                maxlength="245"
                show-word-limit
                placeholder="请输入项目描述"
              />
            </el-form-item>
          </el-col>
          <el-col :span="24">
            <el-form-item label="备注" prop="remark">
              <el-input
                v-model="ruleForm.remark"
                type="textarea"
                :rows="3"
                maxlength="245"
                show-word-limit
                placeholder="请输入备注"
              />
            </el-form-item>
          </el-col>
        </el-row>
      </el-form>
      <template #footer>
        <span class="dialog-footer">
          <el-button size="small" @click="onCancel">取消</el-button>
          <el-button type="primary" size="small" @click="onSubmit">提交</el-button>
        </span>
      </template>
    </el-dialog>
  </div>
</template>

<script lang="ts">
import { reactive, toRefs, ref, unref, getCurrentInstance, nextTick } from "vue";
import { ElMessage } from "element-plus";
import type { FormRules } from "element-plus";
import { updateProjectInfo, addProjectInfo, checkProjectCode } from "/@/api/research/project";
import { projectStatusOptions } from "../projectStatus";

const defaultForm = () => ({
  id: 0,
  prjName: "",
  prjCode: "",
  prjType: "",
  prjStatus: "正常",
  prjDesc: "",
  startDate: "",
  endDate: "",
  manager: "",
  money: "",
  remark: "",
  createBy: "",
  updateBy: "",
});

export default {
  name: "ProjectEditModule",
  props: {
    title: {
      type: String,
      default: () => "",
    },
  },
  setup() {
    const { proxy } = getCurrentInstance() as any;
    const ruleFormRef = ref<HTMLElement | null>(null);

    const state = reactive({
      isShowDialog: false,
      ruleForm: defaultForm(),
      ruleRules: {} as FormRules,
    });

    const validateProjectCode = async (_rule: any, value: string, callback: (error?: Error) => void) => {
      const projectCode = value?.trim();
      if (!projectCode) {
        callback(new Error("项目编号不能为空"));
        return;
      }

      try {
        const response = await checkProjectCode({
          prjCode: projectCode,
          id: state.ruleForm.id || undefined,
        });

        if (!response.data) {
          const message = "项目编号已存在";
          ElMessage.error(message);
          callback(new Error(message));
          return;
        }

        callback();
      } catch (_error) {
        const message = "项目编号校验失败";
        ElMessage.error(message);
        callback(new Error(message));
      }
    };

    const validateEndDate = (_rule: any, value: string, callback: (error?: Error) => void) => {
      if (state.ruleForm.startDate && value && new Date(state.ruleForm.startDate).getTime() > new Date(value).getTime()) {
        callback(new Error("结束时间不能早于开始时间"));
        return;
      }
      callback();
    };

    const validateMoney = (_rule: any, value: string, callback: (error?: Error) => void) => {
      if (value === "" || value === null || value === undefined) {
        callback();
        return;
      }
      if (Number(value) < 0) {
        callback(new Error("项目金额不能小于0"));
        return;
      }
      callback();
    };

    state.ruleRules = {
      prjName: [{ required: true, message: "项目名称不能为空", trigger: "blur" }],
      prjCode: [
        { required: true, message: "项目编号不能为空", trigger: "blur" },
        { validator: validateProjectCode, trigger: "blur" },
      ],
      prjStatus: [{ required: true, message: "请选择项目状态", trigger: "change" }],
      endDate: [{ validator: validateEndDate, trigger: "change" }],
      money: [{ validator: validateMoney, trigger: "blur" }],
    };

    const openDialog = async (row: Record<string, any>) => {
      state.ruleForm = {
        ...defaultForm(),
        ...row,
        id: row?.id || 0,
        prjType: row?.prjType ?? "",
        money: row?.money ?? "",
      };
      state.isShowDialog = true;
      await nextTick();
      const formWrap = unref(ruleFormRef) as any;
      formWrap?.clearValidate?.();
    };

    const closeDialog = (row?: object) => {
      proxy.mittBus.emit("onEditProjectModule", row);
      state.isShowDialog = false;
    };

    const onCancel = () => {
      closeDialog();
    };

    const onSubmit = () => {
      const formWrap = unref(ruleFormRef) as any;
      if (!formWrap) return;
      formWrap.validate((valid: boolean) => {
        if (!valid) {
          ElMessage.warning("请先完成表单校验");
          return;
        }

        const payload = {
          ...state.ruleForm,
          prjName: state.ruleForm.prjName.trim(),
          prjCode: state.ruleForm.prjCode.trim(),
          prjType: state.ruleForm.prjType?.trim?.() || "",
          manager: state.ruleForm.manager?.trim?.() || "",
          createBy: state.ruleForm.createBy?.trim?.() || "",
          updateBy: state.ruleForm.updateBy?.trim?.() || "",
          prjDesc: state.ruleForm.prjDesc?.trim?.() || "",
          remark: state.ruleForm.remark?.trim?.() || "",
        };

        const request = state.ruleForm.id ? updateProjectInfo : addProjectInfo;
        request(payload)
          .then(() => {
            ElMessage.success(state.ruleForm.id ? "修改成功" : "新增成功");
            closeDialog(state.ruleForm);
          })
          .catch((error: any) => {
            ElMessage.error(error?.message || "提交失败");
          });
      });
    };

    return {
      projectStatusOptions,
      ruleFormRef,
      openDialog,
      closeDialog,
      onCancel,
      onSubmit,
      ...toRefs(state),
    };
  },
};
</script>

<style scoped>
.dialog-footer {
  text-align: right;
}
</style>
