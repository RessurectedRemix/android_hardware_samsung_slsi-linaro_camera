# Exynos9820 UHD30 HDR10 validation

The native WDR sensor mode and the private 10-bit recording path are distinct.
This branch does not advertise Android's dynamic-range-10-bit capability or
HDR10+, and the normal build rejects PQ/HLG stream requests.

## Isolated laboratory probe

Build this experimental camera branch with the manifest-selected
`hardware/samsung`, Exynos gralloc4 and Codec2 components. The provider must
preserve the full stream usage field in both conversion and reconfiguration.
For a dedicated laboratory build only, uncomment `EXYNOS9820_HDR10_PROBE` in
`N23/hal3/exynos9820/ExynosCameraConfig.h` (or define the same symbol in the
camera module's compiler flags). Leave it undefined in shipping builds.
No device properties, SELinux changes or firmware changes are required.

Use a direct camera HAL test client with these exact constraints:

* One output stream, rear SAK2L4 single-sensor camera, 3840x2160, rotation 0.
* NORMAL operation mode, IMPLEMENTATION_DEFINED input format,
  VIDEO_ENCODER consumer usage without GPU_TEXTURE or HWCOMPOSER.
* Explicit BT.2020, ST2084 (PQ), limited-range dataspace.
* Session and repeating request AE target FPS range [30,30].
* No input, JPEG, RAW, extra preview, HLG, high-speed or physical-ID streams.

The negotiated output must be the private two-image-plane P010_M format,
with VIDEO_PRIVATE_DATA and a separately mapped video metadata plane.
The request converter must select native WDR and the UHD30 WDR setfile.
Only after WDR is active may a successful video result receive the stock
static mastering-display metadata. The probe is not a Camera2 HDR feature
and does not establish support for an HDR preview or mixed stream sessions.

## Required device evidence

1. Build and boot the ROM with the experimental camera branch selected.
   Check the provider, camera HAL, gralloc and Codec2 for loader errors.
2. Confirm normal SDR preview/video, still capture, front, ultra-wide,
   telephoto and ToF behaviour before enabling the probe.
3. Run the isolated probe. Verify V4L2 format, 7680-byte UHD P010 luma
   stride and two-plane allocation, DMA queue/dequeue, sensor WDR control,
   ISP setfile selection and buffer completion. No camera service death,
   timeouts, invalid metadata-plane errors or green/purple frames.
4. Capture at least three seconds of UHD30 HEVC Main 10 from the probe.
   Run `python3 N23/tests/verify_hdr_video.py recording.mp4 --profile pq`.
   A pass checks container/bitstream signalling and sampled presentation
   cadence, not the actual sensor response.
5. If a controlled pre-encoder raw luma plane is available, capture a
   calibrated smooth ramp and add `--raw-luma luma.p010 --raw-stride 7680`.
   This checks P010 packing and evidence of additional luma levels; an
   artificially expanded/dithered SDR signal can still pass the heuristic.
   Confirm the ISP's transfer against calibrated exposure steps and compare
   highlight retention and noise with stock HDR and SDR recordings.
6. Repeat configure/flush/close/reopen and switch back to SDR. Test failure
   handling, long recordings, storage, thermal stability, frame drops,
   encoder EOS and audio/video synchronization with the real recording app.

Enable Android-facing 10-bit profiles only after validated hardware support
(including HLG10 as required by Android's 10-bit capability) and complete
Camera2/Camera CTS/VTS stream-combination and profile tests. Do not advertise
HDR10+ merely because the vendor metadata structure contains dynamic fields;
actual ST 2094-40 generation and encoded metadata must be measured. The
lab probe is intentionally disabled by default.
