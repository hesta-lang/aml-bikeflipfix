LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := BikeFlipFix
LOCAL_SRC_FILES := \
    src/main.cpp \
    src/mod.cpp \
    deps/AndroidModLoader/template_of_mod/mod/logger.cpp \
    deps/AndroidModLoader/template_of_mod/mod/config.cpp

LOCAL_C_INCLUDES := \
    $(LOCAL_PATH)/deps/AndroidModLoader/template_of_mod \
    $(LOCAL_PATH)/deps/aml-psdk

LOCAL_CPPFLAGS += -std=c++17 -O2 -fno-exceptions -fno-rtti
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)
