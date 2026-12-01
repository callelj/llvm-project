// RUN: %check_clang_tidy %s readability-identifier-naming %t -- \
// RUN:   -config="{CheckOptions: { \
// RUN:     readability-identifier-naming.NamespaceCase: lower_case, \
// RUN:     readability-identifier-naming.NamespacePrefixRegexp: '(adc|dma)_', \
// RUN:     readability-identifier-naming.ClassCase: CamelCase, \
// RUN:     readability-identifier-naming.ClassPrefixRegexp: '(Adc|Dma)' \
// RUN:   }}"

// A fix renames all uses of the name.
namespace dma_Core {
// CHECK-MESSAGES: :[[@LINE-1]]:11: warning: invalid case style for namespace 'dma_Core' [readability-identifier-naming]
// CHECK-FIXES: namespace dma_core {
int value;
}
int get_value() { return dma_Core::value; }
// CHECK-FIXES: int get_value() { return dma_core::value; }

namespace adc_sampling {}
namespace sampling {}
// CHECK-MESSAGES: :[[@LINE-1]]:11: warning: invalid case style for namespace 'sampling'; cannot be fixed automatically [readability-identifier-naming]

// The expression does not need a separator when the case style has none.
class DmaChannel {};
class Adc_sampler {};
// CHECK-MESSAGES: :[[@LINE-1]]:7: warning: invalid case style for class 'Adc_sampler' [readability-identifier-naming]
// CHECK-FIXES: class AdcSampler {};
Adc_sampler make_sampler();
// CHECK-FIXES: AdcSampler make_sampler();
class Sampler {};
// CHECK-MESSAGES: :[[@LINE-1]]:7: warning: invalid case style for class 'Sampler'; cannot be fixed automatically [readability-identifier-naming]
