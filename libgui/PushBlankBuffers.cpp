#define LOG_TAG "libgui_shim"

#include <android/native_window.h>
#include <system/graphics.h>
#include <system/window.h>
#include <ui/GraphicBuffer.h>
#include <hardware/gralloc.h>
#include <utils/Errors.h>
#include <utils/Log.h>
#include <utils/StrongPointer.h>

namespace android {

status_t pushBlankBuffersToNativeWindow(ANativeWindow* anw) {
    status_t err = NO_ERROR;
    ANativeWindowBuffer* anb = nullptr;
    int numBufs = 0;
    int minUndequeuedBufs = 0;

    err = native_window_set_scaling_mode(anw, NATIVE_WINDOW_SCALING_MODE_SCALE_TO_WINDOW);
    if (err != NO_ERROR) return err;

    err = native_window_set_buffers_format(anw, HAL_PIXEL_FORMAT_RGBX_8888);
    if (err != NO_ERROR) return err;

    err = native_window_api_connect(anw, NATIVE_WINDOW_API_CPU);
    if (err != NO_ERROR) return err;

    err = anw->query(anw, NATIVE_WINDOW_MIN_UNDEQUEUED_BUFFERS, &minUndequeuedBufs);
    if (err != NO_ERROR) {
        native_window_api_disconnect(anw, NATIVE_WINDOW_API_CPU);
        return err;
    }

    numBufs = minUndequeuedBufs + 1;
    err = native_window_set_buffer_count(anw, numBufs);
    if (err != NO_ERROR) {
        native_window_api_disconnect(anw, NATIVE_WINDOW_API_CPU);
        return err;
    }

    for (int i = 0; i < numBufs + 1; i++) {
        err = native_window_dequeue_buffer_and_wait(anw, &anb);
        if (err != NO_ERROR) break;

        sp<GraphicBuffer> buf(GraphicBuffer::from(anb));

        uint32_t* img = nullptr;
        err = buf->lock(GRALLOC_USAGE_SW_WRITE_OFTEN, (void**)(&img));
        if (err != NO_ERROR) {
            anw->cancelBuffer(anw, anb, -1);
            break;
        }

        if (img != nullptr) {
            memset(img, 0, buf->getStride() * buf->getHeight() * 4);
        }

        err = buf->unlock();
        if (err != NO_ERROR) {
            anw->cancelBuffer(anw, anb, -1);
            break;
        }

        err = anw->queueBuffer(anw, buf->getNativeBuffer(), -1);
        if (err != NO_ERROR) break;
    }

    native_window_api_disconnect(anw, NATIVE_WINDOW_API_CPU);
    return err;
}

} // namespace android