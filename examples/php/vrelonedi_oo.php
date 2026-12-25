<?php
// VrelonEdi PHP 8 FFI OO Wrapper with Properties & Native Events
class VrelonEdiSdk {
    public FFI $ffi;
    public $h;
    public int $events = 0;
    public function __construct(string $dllPath) {
        $this->ffi = FFI::cdef("
            const char* vrelonedi_version(void);
            uint64_t vrelonedi_session_new(void);
            int vrelonedi_session_close(uint64_t);
            int vrelonedi_session_set_property(uint64_t, const char*, const char*);
            int vrelonedi_session_set_event_callback(uint64_t, int (*cb)(uint64_t, uint32_t, const char*, void*), void*);
            int vrelonedi_session_add_segment(uint64_t, const char*);
        ", $dllPath);
        $this->h = $this->ffi->vrelonedi_session_new();
        $this->ffi->vrelonedi_session_set_event_callback($this->h, function($h, $ev, $ptr, $ud) { $this->events++; return 0; }, null);
    }
    public function version(): string { $v = $this->ffi->vrelonedi_version(); return is_string($v) ? $v : FFI::string($v); }
    public function setProperty(string $k, string $v): void {
        $this->ffi->vrelonedi_session_set_property($this->h, $k, $v);
    }
    public function runDemo(): void {
        $this->setProperty('sender_id', 'SENDER01');
        $this->ffi->vrelonedi_session_add_segment($this->h, "BGM+380+INV-2026+9");
    }
    public function close(): void {
        if ($this->h) { $this->ffi->vrelonedi_session_close($this->h); $this->h = null; }
    }
}
if (PHP_SAPI === 'cli' && realpath($argv[0] ?? '') === __FILE__) {
    $dll = $argv[1] ?? 'C:\\Users\\frede\\Projekte\\VrelonEDI\\target\\release\\vrelonedi_ffi.dll';
    $sdk = new VrelonEdiSdk($dll);
    $sdk->runDemo();
    assert($sdk->events >= 1, 'Expected native events');
    echo "VrelonEdi PHP OO FFI PASS (version=" . $sdk->version() . ", events=" . $sdk->events . ")\n";
    $sdk->close();
}
