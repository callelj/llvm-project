// RUN: not clang-tidy %s -checks=readability-identifier-naming \
// RUN:   -config="{CheckOptions: {\
// RUN:   readability-identifier-naming.FunctionCase: lower_case, \
// RUN:   readability-identifier-naming.FunctionPrefix: 'a_', \
// RUN:   readability-identifier-naming.FunctionPrefixRegexp: '(b|c)_', \
// RUN:   readability-identifier-naming.VariableCase: lower_case, \
// RUN:   readability-identifier-naming.VariablePrefixRegexp: '(b|c_', \
// RUN:   }}" -- 2>&1 | FileCheck %s --implicit-check-not="{{warning|error}}:"

// CHECK-DAG: error: 'FunctionPrefix' and 'FunctionPrefixRegexp' cannot both be set; ignoring 'FunctionPrefix' [clang-tidy-config]
// CHECK-DAG: error: invalid regular expression in 'VariablePrefixRegexp': {{.*}} [clang-tidy-config]

// Both problems are errors; with both options set the regular expression is used.
void b_function() {}
void a_function() {}
// CHECK: :[[@LINE-1]]:6: warning: invalid case style for function 'a_function'; cannot be fixed automatically [readability-identifier-naming]

// An invalid expression is an error, and the check then uses no prefix.
int BadVar;
// CHECK: :[[@LINE-1]]:5: warning: invalid case style for variable 'BadVar' [readability-identifier-naming]
