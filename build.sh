#!/bin/sh
set -eu

cc=${CC:-gcc}
cflags=${CFLAGS:--O1 -g -fno-omit-frame-pointer}
ldflags=${LDFLAGS:-}

mkdir -p /out
"$cc" $cflags -I/src -c /src/cvector.c -o /tmp/cvector.o
"$cc" $cflags -I/src -c /src/cvector_fuzzer.c -o /tmp/cvector_fuzzer.o
trace_object=
if [ -f /src/trace.c ]; then
    "$cc" $cflags -c /src/trace.c -o /tmp/autorocq_trace.o
    trace_object=/tmp/autorocq_trace.o
fi
"$cc" $cflags $ldflags /tmp/cvector.o /tmp/cvector_fuzzer.o $trace_object -o /out/cvector_fuzzer
