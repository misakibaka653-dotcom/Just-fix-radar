LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := RadarFix
LOCAL_SRC_FILES := radarfix.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/aml
LOCAL_CPPFLAGS += -std=c++17 -fno-rtti -fno-exceptions -O2
LOCAL_LDLIBS := -llog
include $(BUILD_SHARED_LIBRARY)
