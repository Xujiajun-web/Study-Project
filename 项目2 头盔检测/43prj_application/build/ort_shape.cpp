#include <onnxruntime_cxx_api.h>
#include <iostream>
#include <vector>
#include <string>
int main(int argc, char** argv) {
  if (argc < 2) return 2;
  Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "shape");
  Ort::SessionOptions opts;
  opts.SetIntraOpNumThreads(1);
  std::wstring wpath;
  std::string p = argv[1];
  wpath.assign(p.begin(), p.end());
  Ort::Session session(env, wpath.c_str(), opts);
  Ort::AllocatorWithDefaultOptions alloc;
  size_t nin = session.GetInputCount();
  size_t nout = session.GetOutputCount();
  std::cout << "inputs " << nin << " outputs " << nout << "\n";
  for(size_t i=0;i<nin;++i){
    auto name = session.GetInputNameAllocated(i, alloc);
    auto ti = session.GetInputTypeInfo(i).GetTensorTypeAndShapeInfo();
    auto shape = ti.GetShape();
    std::cout << "input " << i << " " << name.get() << " shape";
    for(auto d:shape) std::cout << " " << d;
    std::cout << " type " << (int)ti.GetElementType() << "\n";
  }
  for(size_t i=0;i<nout;++i){
    auto name = session.GetOutputNameAllocated(i, alloc);
    auto ti = session.GetOutputTypeInfo(i).GetTensorTypeAndShapeInfo();
    auto shape = ti.GetShape();
    std::cout << "output " << i << " " << name.get() << " shape";
    for(auto d:shape) std::cout << " " << d;
    std::cout << " type " << (int)ti.GetElementType() << "\n";
  }
}
