# Commandline with YAML Parsing

## Behaviour

- Use file extension detection to determine if a source file is YAML or Gerber
- Build the internal data structure based on the command-line stuff
- Any YAML file found on the command-line should merge with the current state
  of the data structure, while concatenating the `pages` arrays

## Examples

- `Gerber2PDF -nowarnings job.yaml` should
   run `job.yaml` without warnings
- `Gerber2PDF job.yaml top_silk.grb` should
   add `top_silk.grb` to the page list of `job.yaml`
- `Gerber2PDF job.yaml top_silk.grb` should
   add `top_silk.grb` to the page list of `job.yaml`
- `Gerber2PDF job1.yaml job2.yaml` should
   Concatenate the pages of `job1.yaml` and `job2.yaml`.  Any attributes (like
   `warnings` and `output`) is taken from `job2.yaml`, if present.

