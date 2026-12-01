// RUN: %check_clang_tidy %s readability-identifier-naming %t -- \
// RUN:   -config="{CheckOptions: { \
// RUN:     readability-identifier-naming.AllowTrailingUnderscore: true, \
// RUN:     readability-identifier-naming.GlobalVariableCase: lower_case, \
// RUN:     readability-identifier-naming.GlobalVariablePrefixRegexp: '(adc|uart)_', \
// RUN:     readability-identifier-naming.GlobalVariableHungarianPrefix: LowerCase \
// RUN:   }}"

// The Hungarian notation prefix comes after the prefix matching the expression.
int uart_i_count;
int uart_Count;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable 'uart_Count' [readability-identifier-naming]
// CHECK-FIXES: int uart_i_count;
int adc_i_value_;
int foo_i_count;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable 'foo_i_count'; cannot be fixed automatically [readability-identifier-naming]
