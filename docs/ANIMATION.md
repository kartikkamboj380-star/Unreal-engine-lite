# Camera animation and image sequences

A scene may contain sorted `camera_keys`, each with a nonnegative `frame`, `position`, and optional `look_at` vector. Duplicate frame numbers are rejected. Camera pose is interpolated linearly between adjacent keys, and clamped to the nearest endpoint outside the key range. This is camera-only animation; object transforms, easing curves, playback UI, and motion blur are not implemented.

Render one frame range at a time; frames are written separately and never retained as a video in RAM:

```sh
kce --render-animation scene.kce --output /tmp/frames --start 1 --end 48 --fps 24 --width 640 --height 360 --samples 1
```

Files use `frame_000001.ppm` naming. `--resume` skips a pre-existing frame only if its byte size matches the expected P6 dimensions; otherwise regular overwrite protection applies and the render exits rather than replacing it. FPS is validated and reported; keyframe positions are evaluated directly in frame-number space. There is no audio or FFmpeg/video encoding yet. Output is still PPM.
