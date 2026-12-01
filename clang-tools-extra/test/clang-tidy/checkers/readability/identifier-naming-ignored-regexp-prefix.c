// RUN: %check_clang_tidy %s readability-identifier-naming %t -- \
// RUN:   -config="{CheckOptions: { \
// RUN:     readability-identifier-naming.GlobalVariableCase: lower_case, \
// RUN:     readability-identifier-naming.GlobalVariablePrefix: 'g_', \
// RUN:     readability-identifier-naming.GlobalVariableIgnoredRegexp: '[A-Z]+', \
// RUN:     readability-identifier-naming.GlobalFunctionCase: lower_case, \
// RUN:     readability-identifier-naming.GlobalFunctionPrefix: 'f_', \
// RUN:     readability-identifier-naming.GlobalFunctionIgnoredRegexp: 'f_[A-Z]+' \
// RUN:   }}"

// IgnoredRegexp is matched against the whole name, including the prefix.
int FOO;
int g_FOO;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable 'g_FOO' [readability-identifier-naming]
// CHECK-FIXES: int g_foo;

void f_START(void) {}
void START(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'START' [readability-identifier-naming]
// CHECK-FIXES: void f_start(void) {}
