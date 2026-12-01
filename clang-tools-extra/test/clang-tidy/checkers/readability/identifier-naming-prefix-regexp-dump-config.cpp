// RUN: clang-tidy -checks='-*,readability-identifier-naming' \
// RUN:   -config="{CheckOptions: { \
// RUN:     readability-identifier-naming.GlobalFunctionPrefixRegexp: '(adc|dma)_' \
// RUN:   }}" -dump-config %s -- | FileCheck %s

// CHECK: readability-identifier-naming.GlobalFunctionPrefix: ''
// CHECK: readability-identifier-naming.GlobalFunctionPrefixRegexp: '(adc|dma)_'
