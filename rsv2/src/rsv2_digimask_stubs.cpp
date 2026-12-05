// rsv2 - stubs for Digimask face-scan SDK imports (dmsdk_xbox360.dll, dmdcp_xbox360.dll).

#include "rsv2_pch.h"

#include <rex/logging.h>

#include <atomic>

namespace {
void LogOnce(const char* name, std::atomic<bool>& logged) {
  if (!logged.exchange(true, std::memory_order_relaxed)) {
    REXLOG_INFO("[digimask] stub called: {}", name);
  }
}
}  // namespace

REX_EXTERN(sub_83588904) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588904", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588914) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588914", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588924) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588924", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588934) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588934", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588944) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588944", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588954) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588954", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588964) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588964", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588974) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588974", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588984) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588984", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588994) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588994", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_835889A4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_835889A4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_835889B4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_835889B4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_835889C4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_835889C4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_835889D4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_835889D4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_835889E4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_835889E4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_835889F4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_835889F4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A04) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A04", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A14) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A14", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A24) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A24", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A34) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A34", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A44) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A44", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A54) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A54", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A64) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A64", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A74) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A74", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A84) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A84", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588A94) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588A94", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588AA4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588AA4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588AB4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588AB4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588AC4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588AC4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588AD4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588AD4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588AE4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588AE4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588AF4) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588AF4", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588B04) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588B04", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(sub_83588B14) {
  static std::atomic<bool> logged{false};
  LogOnce("sub_83588B14", logged);
  ctx.r3.u64 = 0;
}

// Xbox Live Vision camera imports (used by Digimask; xboxkrnl_usbcam.cpp is not built by default in rexglue-sdk-nx).
REX_EXTERN(__imp__XUsbcamCreate) {
  static std::atomic<bool> logged{false};
  LogOnce("XUsbcamCreate", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(__imp__XUsbcamDestroy) {
  static std::atomic<bool> logged{false};
  LogOnce("XUsbcamDestroy", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(__imp__XUsbcamGetState) {
  ctx.r3.u64 = 0;  // disconnected
}

REX_EXTERN(__imp__XUsbcamGetConfig) {
  static std::atomic<bool> logged{false};
  LogOnce("XUsbcamGetConfig", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(__imp__XUsbcamSetConfig) {
  static std::atomic<bool> logged{false};
  LogOnce("XUsbcamSetConfig", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(__imp__XUsbcamSetView) {
  static std::atomic<bool> logged{false};
  LogOnce("XUsbcamSetView", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(__imp__XUsbcamGetView) {
  static std::atomic<bool> logged{false};
  LogOnce("XUsbcamGetView", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(__imp__XUsbcamSetCaptureMode) {
  static std::atomic<bool> logged{false};
  LogOnce("XUsbcamSetCaptureMode", logged);
  ctx.r3.u64 = 0;
}

REX_EXTERN(__imp__XUsbcamReadFrame) {
  static std::atomic<bool> logged{false};
  LogOnce("XUsbcamReadFrame", logged);
  ctx.r3.u64 = 0;
}

// Leaf virtual method at 0x82668210 (called indirectly from sub_826680A8 via vtable+0x5EC).
REX_EXTERN(sub_8297CDA8);
REX_EXTERN(sub_82668210) {
  ctx.cr6.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
  if (ctx.cr6.eq) {
    ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 0x294);
  } else {
    ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 0x298);
  }
  ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
  if (ctx.cr6.eq) return;
  ctx.r11.u64 = 0x838B0000ull;
  ctx.r9.s64 = 0;
  ctx.r10.u64 = 0x838B0814ull;
  ctx.r8.s64 = 0;
  ctx.r7.s64 = 0;
  ctx.r6.s64 = 1;
  ctx.r5.s64 = 4;
  sub_8297CDA8(ctx, base);
}

// Leaf virtual getter at 0x82E86BD0 (22 vtable slots, no .pdata entry): writes two fields of the
// object at [r3+0x270] to *r4 and *r5, -1 each when that object is null, and returns 1.
REX_EXTERN(sub_82E86BD0) {
  const uint32_t obj = REX_LOAD_U32(ctx.r3.u32 + 0x270);
  REX_STORE_U32(ctx.r4.u32, obj ? REX_LOAD_U32(obj + 0x2A8) : 0xFFFFFFFFu);
  ctx.r11.u64 = obj ? REX_LOAD_U32(obj + 0x2AC) : 0xFFFFFFFFull;
  REX_STORE_U32(ctx.r5.u32, ctx.r11.u32);
  ctx.r3.u64 = 1;
}

// Massive Inc. in-game ad server lookup: XamEnumerate leaves item count uninitialized and walks off the stack.
REX_EXTERN(sub_83444680);
REX_EXTERN(sub_834472F0) {
  sub_83444680(ctx, base);
  ctx.r3.u64 = 0;
}


