// RUN: %check_clang_tidy %s readability-identifier-naming %t -- \
// RUN:   -config="{CheckOptions: { \
// RUN:     readability-identifier-naming.DefaultCase: lower_case, \
// RUN:     readability-identifier-naming.DefaultPrefixRegexp: '(adc|dma|uart)_' \
// RUN:   }}"

// DefaultPrefixRegexp applies to every kind of identifier without a style of
// its own, including the use of a name.
void uart_InitPort(void);
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for identifier 'uart_InitPort' [readability-identifier-naming]
// CHECK-FIXES: void uart_init_port(void);
void dma_use(void) { uart_InitPort(); }
// CHECK-FIXES: void dma_use(void) { uart_init_port(); }
int dma_Count;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for identifier 'dma_Count' [readability-identifier-naming]
// CHECK-FIXES: int dma_count;
int foo_value;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for identifier 'foo_value'; cannot be fixed automatically [readability-identifier-naming]
// CHECK-FIXES: int foo_value;
