#include <jni.h>
#include <vulkan/vulkan.h>

#include <cstdint>
#include <sstream>
#include <string>
#include <vector>

namespace {
std::string json_escape(const std::string& value) {
    std::string out;
    out.reserve(value.size());
    for (const char ch : value) {
        if (ch == '"' || ch == '\\') out.push_back('\\');
        if (ch == '\n' || ch == '\r') continue;
        out.push_back(ch);
    }
    return out;
}

std::string probe_vulkan() {
    uint32_t loader_version = VK_API_VERSION_1_0;
    const auto enumerate_version = reinterpret_cast<PFN_vkEnumerateInstanceVersion>(
        vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceVersion"));
    if (enumerate_version != nullptr && enumerate_version(&loader_version) != VK_SUCCESS) {
        loader_version = VK_API_VERSION_1_0;
    }

    VkApplicationInfo app_info{};
    app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app_info.pApplicationName = "VODKA PORT";
    app_info.applicationVersion = 1;
    app_info.pEngineName = "VODKA Android bridge";
    app_info.engineVersion = 1;
    app_info.apiVersion = loader_version < VK_API_VERSION_1_1 ? loader_version : VK_API_VERSION_1_1;

    VkInstanceCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    create_info.pApplicationInfo = &app_info;

    VkInstance instance = VK_NULL_HANDLE;
    const VkResult create_result = vkCreateInstance(&create_info, nullptr, &instance);
    if (create_result != VK_SUCCESS) {
        std::ostringstream result;
        result << "{\"available\":false,\"loader_api\":\""
               << VK_VERSION_MAJOR(loader_version) << "."
               << VK_VERSION_MINOR(loader_version) << "\",\"error\":"
               << static_cast<int>(create_result) << "}";
        return result.str();
    }

    uint32_t count = 0;
    VkResult enumerate_result = vkEnumeratePhysicalDevices(instance, &count, nullptr);
    std::string device_name;
    if (enumerate_result == VK_SUCCESS && count > 0) {
        std::vector<VkPhysicalDevice> devices(count);
        enumerate_result = vkEnumeratePhysicalDevices(instance, &count, devices.data());
        if (enumerate_result == VK_SUCCESS && count > 0) {
            VkPhysicalDeviceProperties properties{};
            vkGetPhysicalDeviceProperties(devices.front(), &properties);
            device_name = properties.deviceName;
        }
    }
    vkDestroyInstance(instance, nullptr);

    std::ostringstream result;
    result << "{\"available\":" << (device_name.empty() ? "false" : "true")
           << ",\"loader_api\":\"" << VK_VERSION_MAJOR(loader_version)
           << "." << VK_VERSION_MINOR(loader_version)
           << "\",\"device\":\"" << json_escape(device_name) << "\"}";
    return result.str();
}
}  // namespace

extern "C" JNIEXPORT jstring JNICALL
Java_com_vodkaport_launcher_VodkaAndroidBridge_nativeProbe(JNIEnv* env, jobject) {
    const std::string result = std::string("{\"bridge\":\"loaded\",\"abi\":\"") +
#if defined(__aarch64__)
        "arm64-v8a"
#elif defined(__x86_64__)
        "x86_64"
#elif defined(__arm__)
        "armeabi-v7a"
#else
        "unknown"
#endif
        + "\",\"runtime\":\"not_ported\",\"vulkan\":" + probe_vulkan() + "}";
    return env->NewStringUTF(result.c_str());
}
