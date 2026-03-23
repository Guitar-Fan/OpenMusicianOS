# Custom Notation Format (v0)

Simple text format currently supported by the starter parser.

## Grammar

- `TEMPO <bpm>`
- `TRACK <name>`
- `<pitch> <beats>` note lines inside a track
- `REST <beats>` for silence
- `ENDTRACK`

## Pitch examples

- C4
- D#4
- A3
- REST

## Example

```text
TEMPO 128

TRACK lead
C4 1
D4 1
E4 2
ENDTRACK
```
