# Decoding Calibration

## Specification blind spots

The following cases are not explicitly addressed by the specification:

- **Zero handling:** Is zero (`0` or `zero`) considered a valid digit?
- **Overlapping matches:** Are overlapping digit patterns allowed? (e.g `twone`)
- **Single-digit input:** If a line contains only one valid digit
  (e.g. `one`), should it be interpreted as `11` or considered invalid?
  
 
