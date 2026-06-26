#include <onnxruntime_cxx_api.h>
#include <iostream>
#include <vector>
#include <array>
int main(int argc, char** argv) {
  try {
    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "run");
    Ort::SessionOptions opts; opts.SetIntraOpNumThreads(1);
    std::string p=argv[1]; std::wstring wp(p.begin(), p.end());
    Ort::Session s(env, wp.c_str(), opts);
    Ort::AllocatorWithDefaultOptions a;
    auto in=s.GetInputNameAllocated(0,a); auto out=s.GetOutputNameAllocated(0,a);
    const char* ins[]={in.get()}; const char* outs[]={out.get()};
    std::vector<float> data(1*3*640*640, 0.5f);
    std::array<int64_t,4> shape={1,3,640,640};
    auto mi=Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    auto t=Ort::Value::CreateTensor<float>(mi,data.data(),data.size(),shape.data(),shape.size());
    auto y=s.Run(Ort::RunOptions{nullptr},ins,&t,1,outs,1);
    auto sh=y[0].GetTensorTypeAndShapeInfo().GetShape();
    std::cout<<"ok"; for(auto d:sh) std::cout<<" "<<d; std::cout<<" first="<<y[0].GetTensorData<float>()[0]<<"\n";
  } catch(const std::exception& e) { std::cerr<<e.what()<<"\n"; return 1; }
}
