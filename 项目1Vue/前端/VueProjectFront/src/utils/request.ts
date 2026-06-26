import axios from "axios";
import { ElMessage, ElMessageBox } from "element-plus";
import { Session } from "/@/utils/storage";

const service = axios.create({
  baseURL: import.meta.env.VITE_API_URL as any,
  timeout: 50000,
  headers: { "Content-Type": "application/json" },
});

service.interceptors.request.use(
  (config) => {
    if (Session.get("token")) {
      config.headers.common["AUTH-TOKEN"] = `${Session.get("token")}`;
    }
    return config;
  },
  (error) => Promise.reject(error)
);

service.interceptors.response.use(
  (response) => {
    const res = response.data;
    if (res.code && res.code !== 200) {
      if (res.code === 401 || res.code === 4001) {
        Session.clear();
        window.location.href = "/";
        ElMessageBox.alert("你已被登出，请重新登录", "提示", {})
          .then(() => {})
          .catch(() => {});
      }

      const message = res.msg || "请求失败";
      if (res.code !== 401 && res.code !== 4001) {
        ElMessage.error(message);
      }
      return Promise.reject(new Error(message));
    }
    return response.data;
  },
  (error) => {
    if (error.message.indexOf("timeout") !== -1) {
      ElMessage.error("网络超时");
    } else if (error.message === "Network Error") {
      ElMessage.error("网络连接错误");
    } else if (error.response?.data?.msg) {
      ElMessage.error(error.response.data.msg);
    } else if (error.response?.statusText) {
      ElMessage.error(error.response.statusText);
    } else {
      ElMessage.error("接口路径找不到");
    }
    return Promise.reject(error);
  }
);

export default service;
