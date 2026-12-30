package com.vodkaport.launcher

/**
 * JNI boundary for Android port work. This probes device capabilities only;
 * it is not the Vodka Continued runtime and cannot launch the game.
 */
object VodkaAndroidBridge {
    private val libraryLoaded: Boolean

    init {
        libraryLoaded = try {
            System.loadLibrary("vodka_android_bridge")
            true
        } catch (_: UnsatisfiedLinkError) {
            false
        }
    }

    data class Probe(
        val bridgeLoaded: Boolean,
        val abi: String,
        val runtimeState: String,
        val vulkanAvailable: Boolean,
        val vulkanApi: String?,
        val gpuName: String?,
        val error: String?
    )

    fun inspect(): Probe {
        val deviceAbi = android.os.Build.SUPPORTED_ABIS.firstOrNull() ?: "unknown"
        if (!libraryLoaded) {
            return Probe(false, deviceAbi, "not_ported", false, null, null,
                "Android JNI bridge is not packaged")
        }

        return try {
            val raw = org.json.JSONObject(nativeProbe())
            val vulkan = raw.optJSONObject("vulkan")
            Probe(
                bridgeLoaded = true,
                abi = raw.optString("abi", deviceAbi),
                runtimeState = raw.optString("runtime", "not_ported"),
                vulkanAvailable = vulkan?.optBoolean("available", false) == true,
                vulkanApi = vulkan?.optString("loader_api")?.takeIf { it.isNotBlank() },
                gpuName = vulkan?.optString("device")?.takeIf { it.isNotBlank() },
                error = vulkan?.optString("error")?.takeIf { it.isNotBlank() }
            )
        } catch (error: Exception) {
            Probe(true, deviceAbi, "not_ported", false, null, null,
                error.message ?: "Vulkan probe failed")
        }
    }

    private external fun nativeProbe(): String
}
