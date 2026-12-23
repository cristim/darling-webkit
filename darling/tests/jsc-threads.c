// CFLAGS: -framework JavaScriptCore
// Evaluates a script on the main thread and on three new ones. On arm64 the first
// allocation in JavaScriptCore crashed when it read the thread's data directly.
#include <JavaScriptCore/JavaScriptCore.h>
#include <pthread.h>
#include <stdio.h>

static void* evaluate(void* name)
{
	JSGlobalContextRef context = JSGlobalContextCreate(NULL);
	JSStringRef script = JSStringCreateWithUTF8CString(
		"var s = 0; for (var i = 0; i < 100000; i++) s += [i % 3].length; s");
	JSValueRef exception = NULL;
	JSValueRef value = JSEvaluateScript(context, script, NULL, NULL, 1, &exception);
	double result = value ? JSValueToNumber(context, value, NULL) : -1;
	JSStringRelease(script);
	JSGlobalContextRelease(context);
	printf("%s: %s: %g\n", result == 100000 && !exception ? "PASS" : "FAIL", (const char*)name, result);
	return result == 100000 && !exception ? NULL : (void*)1;
}

int main(void)
{
	void* failed = evaluate("main thread");
	for (int i = 0; i < 3; i++) {
		pthread_t thread;
		void* result = (void*)1;
		if (pthread_create(&thread, NULL, evaluate, "new thread") || pthread_join(thread, &result) || result)
			failed = (void*)1;
	}
	return failed ? 1 : 0;
}
