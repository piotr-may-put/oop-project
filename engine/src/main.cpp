#include "./../inc/project_Bridge.h"

#include <sstream>
#include <string>

JNIEXPORT jstring JNICALL Java_project_Bridge_sendCommand(
    JNIEnv* env,
    jobject /* this */,
    jstring command
) {
    const char* rawCmd = env->GetStringUTFChars(command, nullptr);
    std::string input(rawCmd ? rawCmd : "");
    if (rawCmd) {
        env->ReleaseStringUTFChars(command, rawCmd);
    }

    std::istringstream iss(input);
    std::string op;
    long long a = 0, b = 0;

    std::string output;
    iss >> op;

    if ( op == "ADD" && (iss >> a >> b)) {
        long long c = a + b;
        output = "RESULT " + std::to_string(c);
    } else if ( op == "MULTIPLY" && (iss >> a >> b)) {
        long long c = a * b;
        output = "RESULT " + std::to_string(c);
    } 
  
    else {
        output = "ERROR INVALID_COMMAND";
    }

    return env->NewStringUTF(output.c_str());
}