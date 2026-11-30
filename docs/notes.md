# Decoding Calibration

## Specification blind spots

The following cases are not explicitly addressed by the specification:

- **Zero handling:** Is zero (`0` or `zero`) considered a valid digit?
- **Overlapping matches:** Are overlapping digit patterns allowed? (e.g `twone`)
- **Single-digit input:** If a line contains only one valid digit
  (e.g. `one`), should it be interpreted as `11` or considered invalid?
  
 
# Decoding Map

## Specification blind spots

The following cases are not explicitly addressed by the specification:

- **Merged coordinates:** Is a symbol between two coordinates validates both? (e.g. 4157*1114)
- **Too many coordinates:** When a line contains 3 or even more coordinates. Handle it as invalid or use the first 2?
- **Symbols:** Specification states "A dot is not a valid symbol.". I will handle everything not a digit or a dot as symbol.
  Strange effect: even whitespace can be a symbol
- **Overflow** map.txt contains one line where the coordinate is invalid because of minute overflow `4566=`
