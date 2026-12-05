# taptool

Simple utility to list and extract from ZX Spectrum TAP files.  The TAP file
format is described [here](https://sinclair.wiki.zxnet.co.uk/wiki/TAP_format).

# Usage

```
taptool [-x filename outfile] tapfile
```

|**Switch**|**Description**|
|-|-|
|`-x filename outfile`|Extract the specified `filename` from the TAP file `tapfile` into `outfile`.|

|**Argument**|**Description**|
|-|-|
|`tapfile`|Specifies the TAP file to list contents or extract from.|

# License

`taptool` is released under version 3 of GNU General Public License.

# Building

Building should work fine on any ISO C system, though it is expected that
output is in ASCII, or a superset of it.
