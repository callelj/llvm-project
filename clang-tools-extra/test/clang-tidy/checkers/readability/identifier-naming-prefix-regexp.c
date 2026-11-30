// RUN: %check_clang_tidy %s readability-identifier-naming %t -- \
// RUN:   -config="{CheckOptions: { \
// RUN:     readability-identifier-naming.GlobalFunctionCase: lower_case, \
// RUN:     readability-identifier-naming.GlobalFunctionPrefixRegexp: '(adc|dma|uart)_', \
// RUN:     readability-identifier-naming.GlobalVariableCase: lower_case, \
// RUN:     readability-identifier-naming.GlobalVariablePrefixRegexp: 'adc_|dma_', \
// RUN:     readability-identifier-naming.TypedefCase: lower_case, \
// RUN:     readability-identifier-naming.TypedefPrefixRegexp: '(adc|dma|uart)_', \
// RUN:     readability-identifier-naming.TypedefSuffix: '_t', \
// RUN:     readability-identifier-naming.MacroDefinitionCase: UPPER_CASE, \
// RUN:     readability-identifier-naming.MacroDefinitionPrefixRegexp: '(ADC|DMA)_', \
// RUN:     readability-identifier-naming.GlobalConstantCase: lower_case, \
// RUN:     readability-identifier-naming.GlobalConstantPrefixRegexp: '[a-z_]+_', \
// RUN:     readability-identifier-naming.ParameterCase: lower_case, \
// RUN:     readability-identifier-naming.ParameterIgnoredRegexp: 'ignored_Param' \
// RUN:   }}"

// Functions: a valid prefix is kept when the rest of the name is fixed.
void uart_init(void) {}
void adc_start_conversion(void) {}
void dma_Transfer(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'dma_Transfer' [readability-identifier-naming]
// CHECK-FIXES: void dma_transfer(void) {}
void uart_InitPort(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'uart_InitPort' [readability-identifier-naming]
// CHECK-FIXES: void uart_init_port(void) {}

// Functions: without a valid prefix there is no fix, as the prefix to add is
// unknown.
void foo_init(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'foo_init'; cannot be fixed automatically [readability-identifier-naming]
// CHECK-FIXES: void foo_init(void) {}
void init(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'init'; cannot be fixed automatically [readability-identifier-naming]
// CHECK-FIXES: void init(void) {}
// The prefix must be at the start of the name.
void my_uart_init(void) {}
// CHECK-MESSAGES: :[[@LINE-1]]:6: warning: invalid case style for global function 'my_uart_init'; cannot be fixed automatically [readability-identifier-naming]
// CHECK-FIXES: void my_uart_init(void) {}

// Top-level alternation in the expression applies to the whole prefix.
int adc_count;
int dma_ok;
int adc_Count;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable 'adc_Count' [readability-identifier-naming]
// CHECK-FIXES: int adc_count;
int dma_Ok;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable 'dma_Ok' [readability-identifier-naming]
// CHECK-FIXES: int dma_ok;
int uart_count;
// CHECK-MESSAGES: :[[@LINE-1]]:5: warning: invalid case style for global variable 'uart_count'; cannot be fixed automatically [readability-identifier-naming]
// CHECK-FIXES: int uart_count;

// A suffix is checked after the prefix is removed.
typedef int uart_baud_rate_t;
typedef int dma_Channel_t;
// CHECK-MESSAGES: :[[@LINE-1]]:13: warning: invalid case style for typedef 'dma_Channel_t' [readability-identifier-naming]
// CHECK-FIXES: typedef int dma_channel_t;
typedef int uart_baud_rate;
// CHECK-MESSAGES: :[[@LINE-1]]:13: warning: invalid case style for typedef 'uart_baud_rate' [readability-identifier-naming]
// CHECK-FIXES: typedef int uart_baud_rate_t;

// Macros.
#define ADC_ENABLE 1
#define DMA_MAX_COUNT 2
#define DMA_burstSize 3
// CHECK-MESSAGES: :[[@LINE-1]]:9: warning: invalid case style for macro definition 'DMA_burstSize' [readability-identifier-naming]
// CHECK-FIXES: #define DMA_BURST_SIZE 3
#define UART_ENABLE 1
// CHECK-MESSAGES: :[[@LINE-1]]:9: warning: invalid case style for macro definition 'UART_ENABLE'; cannot be fixed automatically [readability-identifier-naming]

// Kinds without a prefix regular expression are not affected.
void uart_use(int Param, int ignored_Param) {}
// CHECK-MESSAGES: :[[@LINE-1]]:19: warning: invalid case style for parameter 'Param' [readability-identifier-naming]
// CHECK-FIXES: void uart_use(int param, int ignored_Param) {}

// A prefix expression that can also match part of the rest of the name is
// ambiguous: the longest match is the prefix, so everything up to the last
// underscore is accepted as the prefix.
const int any_thing = 1;
const int any_thing_Value = 2;
// CHECK-MESSAGES: :[[@LINE-1]]:11: warning: invalid case style for global constant 'any_thing_Value' [readability-identifier-naming]
// CHECK-FIXES: const int any_thing_value = 2;
const int nothing = 3;
// CHECK-MESSAGES: :[[@LINE-1]]:11: warning: invalid case style for global constant 'nothing'; cannot be fixed automatically [readability-identifier-naming]
