// RUN: %check_clang_tidy %s readability-identifier-naming %t -- \
// RUN:   -config="{CheckOptions: { \
// RUN:     readability-identifier-naming.GlobalFunctionCase: lower_case, \
// RUN:     readability-identifier-naming.GlobalFunctionPrefixRegexp: '[A-Z]{2,4}_[a-z]+_', \
// RUN:     readability-identifier-naming.GlobalVariableCase: lower_case, \
// RUN:     readability-identifier-naming.GlobalVariablePrefixRegexp: '([A-Za-z]+_){1,2}', \
// RUN:     readability-identifier-naming.TypedefCase: CamelCase, \
// RUN:     readability-identifier-naming.TypedefPrefixRegexp: '[A-Z]+_[A-Z][A-Za-z0-9]*_', \
// RUN:     readability-identifier-naming.GlobalConstantCase: UPPER_CASE, \
// RUN:     readability-identifier-naming.GlobalConstantPrefixRegexp: '[[:upper:]]+_' \
// RUN:   }}"

// A prefix made of an upper case component of 2-4 letters and a lower case
// module name, such as UART_drv_.
void UART_drv_init(void) {}
void ADCX_core_start(void) {}
void UART_drv_InitPort(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'UART_drv_InitPort' [readability-identifier-naming]
// CHECK-FIXES: void UART_drv_init_port(void) {}
// Each of these has a part that does not match the prefix expression.
void uart_drv_init(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'uart_drv_init'; cannot be fixed automatically [readability-identifier-naming]
void UART_Drv_init(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'UART_Drv_init'; cannot be fixed automatically [readability-identifier-naming]
void UARTX_drv_init(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'UARTX_drv_init'; cannot be fixed automatically [readability-identifier-naming]
void UART_init(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'UART_init'; cannot be fixed automatically [readability-identifier-naming]

// One or two letter-only components, such as g_ or uart_drv_.
int g_count;
int uart_drv_count;
int uart_drv_Count;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable 'uart_drv_Count' [readability-identifier-naming]
// CHECK-FIXES: int uart_drv_count;
int uart1_count;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable 'uart1_count'; cannot be fixed automatically [readability-identifier-naming]
int _count;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable '_count'; cannot be fixed automatically [readability-identifier-naming]
int count;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable 'count'; cannot be fixed automatically [readability-identifier-naming]
// Only the prefix is limited to two components. The prefix is the longest
// match, and the rest of the name is checked by the case style only, which
// accepts underscores, so this is valid: the prefix is a_b_ and the rest is
// c_count.
int a_b_c_count;

// An upper case component followed by a CamelCase component, such as
// UART_MyMiddle_, with the rest of the name in CamelCase.
typedef int UART_MyMiddle_MyType;
typedef int UART_MyMiddle_myType;
// CHECK-MESSAGES: :[[@LINE-1]]:13: warning: invalid case style for typedef 'UART_MyMiddle_myType' [readability-identifier-naming]
// CHECK-FIXES: typedef int UART_MyMiddle_MyType;
typedef int UART_myMiddle_MyType;
// CHECK-MESSAGES: :[[@LINE-1]]:13: warning: invalid case style for typedef 'UART_myMiddle_MyType'; cannot be fixed automatically [readability-identifier-naming]
typedef int UART_MyType;
// CHECK-MESSAGES: :[[@LINE-1]]:13: warning: invalid case style for typedef 'UART_MyType'; cannot be fixed automatically [readability-identifier-naming]
typedef int uart_MyMiddle_MyType;
// CHECK-MESSAGES: :[[@LINE-1]]:13: warning: invalid case style for typedef 'uart_MyMiddle_MyType'; cannot be fixed automatically [readability-identifier-naming]

// POSIX character classes can be used.
const int ADC_MAX = 1;
const int DMA_MAX = 2;
const int Adc_Min = 3;
// CHECK-MESSAGES: :[[@LINE-1]]:11: warning: invalid case style for global constant 'Adc_Min'; cannot be fixed automatically [readability-identifier-naming]
