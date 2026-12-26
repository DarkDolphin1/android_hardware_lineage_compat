#include <gui/Surface.h>
#include <binder/IBinder.h>

namespace android {

// android::Surface::Surface(const sp<IGraphicBufferProducer>&, bool,
//                                      const sp<IBinder>&)
extern "C" void
_ZN7android7SurfaceC1ERKNS_2spINS_22IGraphicBufferProducerEEEbRKNS1_INS_7IBinderEEE(
        Surface* thiz,
        const sp<IGraphicBufferProducer>& igbp,
        bool controlledByApp,
        const sp<IBinder>&) {
    new (thiz) Surface(igbp, controlledByApp);
}

} // namespace android