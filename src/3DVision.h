//This header can be used for C++ programs, whereas nvstusb.h works only for C programs!


struct nvstusb_context;

enum nvstusb_eye
{
  nvstusb_left=0,
  nvstusb_right,
  nvstusb_quad,
};

extern "C" nvstusb_context *nvstusb_init(char const *fw);
extern "C" void nvstusb_set_rate(nvstusb_context *ctx,float rate);
extern "C" void nvstusb_swap(nvstusb_context *ctx,nvstusb_eye eye,void (*swapfunc)());