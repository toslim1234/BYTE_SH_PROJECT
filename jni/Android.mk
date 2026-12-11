LOCAL_PATH := $(call my-dir)


include $(CLEAR_VARS)
#[[使用opengl绘制，否则使用vulkan绘制]] (1=opengl)(0=vulkan)
OPENGL_DRAW = 1

LOCAL_MODULE := test.sh

LOCAL_CFLAGS := -std=c++17
LOCAL_CFLAGS += -fvisibility=hidden
LOCAL_CPPFLAGS := -std=c++17
LOCAL_CPPFLAGS += -fvisibility=hidden

LOCAL_CFLAGS += -DVK_USE_PLATFORM_ANDROID_KHR
LOCAL_CPPFLAGS += -DVK_USE_PLATFORM_ANDROID_KHR


ifeq ($(OPENGL_DRAW), 1)
   LOCAL_CFLAGS += -DUSE_OPENGL
   LOCAL_CPPFLAGS += -DUSE_OPENGL
endif

LOCAL_CPPFLAGS += -w -s -Wno-error=format-security -fvisibility=hidden -Werror -std=c++17
LOCAL_CPPFLAGS += -Wno-error=c++11-narrowing -fpermissive -Wall -fexceptions

# ── ANTI-CRACK HARDENING FLAGS ─────────────────────────────────────────────
# Strip all symbols from the final binary
LOCAL_CFLAGS   += -s
LOCAL_CPPFLAGS += -s
# Disable RTTI and exception info leakage (reduces symbol exposure)
LOCAL_CPPFLAGS += -fno-rtti
# Stack protector — detect stack smashing (anti-exploit)
LOCAL_CFLAGS   += -fstack-protector-strong
LOCAL_CPPFLAGS += -fstack-protector-strong
# Control Flow Integrity + LTO — requires NDK r23+ and full LTO linker support
# NDK 21 does NOT support this without special linker flags — keep commented
#LOCAL_CFLAGS   += -fsanitize=cfi -flto
#LOCAL_CPPFLAGS += -fsanitize=cfi -flto
#LOCAL_LDFLAGS  += -flto
# Position Independent Executable — ASLR friendly
LOCAL_CFLAGS   += -fPIE
LOCAL_CPPFLAGS += -fPIE
LOCAL_LDFLAGS  += -pie
# Full RELRO — make GOT read-only after startup (anti-GOT overwrite)
LOCAL_LDFLAGS  += -Wl,-z,relro,-z,now
# Strip debug info from linker output
LOCAL_LDFLAGS  += -Wl,--strip-all
# Remove unused sections — reduces attack surface
LOCAL_LDFLAGS  += -Wl,--gc-sections
LOCAL_CFLAGS   += -ffunction-sections -fdata-sections
LOCAL_CPPFLAGS += -ffunction-sections -fdata-sections
# ── END ANTI-CRACK FLAGS ───────────────────────────────────────────────────
#引入头文件到全局#
#LOCAL_C_INCLUDES += $(LOCAL_PATH)/include/Android_draw/
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include/Android_touch/
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include/Android_vulkan
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include/ImGui
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include/ImGui/backends
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include/Memory



LOCAL_SRC_FILES := \
    src/main.cpp \
    src/Android_draw/draw.cpp \
    src/Android_touch/TouchHelperA.cpp \
    src/Android_touch/touch.cpp \
    src/ImGui/imgui.cpp \
    src/ImGui/imgui_demo.cpp \
    src/ImGui/imgui_draw.cpp \
    src/ImGui/imgui_tables.cpp \
    src/ImGui/imgui_widgets.cpp \
    src/ImGui/backends/imgui_impl_android.cpp \
    src/Memory/MemoryTools.cpp \
    src/Memory/Memory.cpp \
    

ifeq ($(OPENGL_DRAW), 1)
    LOCAL_SRC_FILES += src/ImGui/backends/imgui_impl_opengl3.cpp
else
    LOCAL_SRC_FILES += src/ImGui/backends/imgui_impl_vulkan.cpp 
    LOCAL_SRC_FILES += src/Android_vulkan/vulkan_wrapper.cpp 
    LOCAL_SRC_FILES += src/Android_vulkan/VulkanUtils.cpp
endif


# ── INCLUDE PATHS UNTUK CURL & OPENSSL ──
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include/external/curl-android-arm64-v8a/include
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include/external/openssl-android-arm64-v8a/include

LOCAL_LDFLAGS += -lEGL -lGLESv2 -lGLESv3 -landroid -llog -ldl -lz

# ── STATIC LIBRARIES ──
LOCAL_LDFLAGS += $(LOCAL_PATH)/include/external/curl-android-arm64-v8a/lib/libcurl.a
LOCAL_LDFLAGS += $(LOCAL_PATH)/include/external/openssl-android-arm64-v8a/lib/libssl.a
LOCAL_LDFLAGS += $(LOCAL_PATH)/include/external/openssl-android-arm64-v8a/lib/libcrypto.a

LOCAL_STATIC_LIBRARIES :=
LOCAL_CPP_FEATURES     := exceptions

include $(BUILD_EXECUTABLE) #可执行文件
