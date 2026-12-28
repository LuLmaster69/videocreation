# The Silent Relay · 3D production kit

This folder contains the editable source for the 6:32 Team Spica episode. It renders on the CPU at 960 × 540 and 20 fps. The five lossless audio files are included. No external voice service or GPU is required to rebuild the episode.

## Run on Linux or Windows with WSL

Clone the repository or extract the repository ZIP. Open a terminal in `kit`. On Ubuntu or Debian, install the dependencies and try a five-second preview.

```sh
sudo apt install g++ ffmpeg python3 python3-numpy python3-scipy
bash build.sh preview
```

Check `build/preview.mp4`. To render the whole episode, run the following command.

```sh
bash build.sh full
```

The output is `build/The-Silent-Relay.mp4` with stereo AAC and selectable English subtitles. The build replaces generated files inside `build/`. Use `JOBS=1 bash build.sh full` for a single render worker. Three run by default.

## Edit a scene

- **Dialogue** — `lines.json` lists the 119 shots in order. Each row has a zero-based shot ID (`i`), speaker (`k`), caption (`t`), and start and end times (`a`, `b`) in seconds within that speaker's recording. Editing captions does not synthesize new dialogue.
- **Recordings** — In `audio/`, G is Gold Ship, M is Mejiro McQueen, T is Tokai Teio, S is Special Week and B is the score. When replacing dialogue, keep the lines in speaker order and allow 0.75 seconds of silence between cues. The build converts FLAC files to 48 kHz stereo WAV.
- **Lip sync** — `mix.py` measures the voice energy and frequency balance every 50 ms to animate mouth opening and rounding. It estimates shapes from sound and does not perform phoneme alignment.
- **Acting** — In `film.cpp`, edit the corresponding entry in `poses[]` to choose a pose from 0 through 19. The `actor` function controls the body, passing hands and props. The `head` function controls faces and ears. The `frame` function selects scene, cast and camera. Shot IDs 32–34 and 57–59 include the custom bell transfers.
- **Music and effects** — `score.py` mixes the backing track and times the footsteps, bells and comic accents.

For a new story, make a working copy first. The staging and audio cues use this specific shot order. If you add, delete or reorder shots, update the pose list, shot checks, score ranges and the fixed speech buffer in `mix.py` together. The preview also processes the full timeline before rendering the first 100 frames.
