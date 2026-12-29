#include <jni.h>
#include <string>
#include <android/log.h>

#define LOG_TAG "KHStudioNative"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

struct PlayerStats {
    int level;
    float baseDamage;
    float multiplier;
};

// Hitung damage sederhana (contoh logic native untuk game/porting)
static float calculateDamage(const PlayerStats& stats) {
    if (stats.level <= 0) return 0.0f;
    return (stats.baseDamage + (stats.level * 2.5f)) * stats.multiplier;
}

extern "C" {

// 1. Tes return String ke Java
JNIEXPORT jstring JNICALL
Java_com_khstudio_app_MainActivity_stringFromJNI(JNIEnv* env, jobject /* this */) {
    std::string msg = "Hello from KHStudio Native C++!";
    LOGI("JNI called: %s", msg.c_str());
    return env->NewStringUTF(msg.c_str());
}

// 2. Tes hitung angka (float) dari Java -> C++ -> Java
JNIEXPORT jfloat JNICALL
Java_com_khstudio_app_MainActivity_calcDamage(
        JNIEnv* env,
        jobject /* this */,
        jint level,
        jfloat baseDamage,
        jfloat multiplier) {
    PlayerStats stats{level, baseDamage, multiplier};
    float result = calculateDamage(stats);
    LOGI("Level %d -> Damage: %.2f", level, result);
    return result;
}

} // extern "C"
