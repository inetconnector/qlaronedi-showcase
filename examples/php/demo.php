<?php
declare(strict_types=1);
/**
 * VrelonEDI — PHP 8.x FFI Integration Example (Zero Composer Dependencies).
 */
$libPath = getenv('RENDERLABELS_SDK_LIB') ?: './vrelonedi_ffi.so';
if (!is_file($libPath)) {
    echo "VrelonEDI PHP FFI Demo — Set RENDERLABELS_SDK_LIB to vrelonedi_ffi.dll/.so\n";
    exit(0);
}
$ffi = FFI::cdef("const char* vrelonedi_version(void);", $libPath);
echo "VrelonEDI Engine Version: " . FFI::string($ffi->vrelonedi_version()) . "\n";
