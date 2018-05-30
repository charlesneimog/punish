double chord
============

duplicate patch chords

# Usage

### removing fan-outs
- Select objects with fan-outs
- Press <kbd>Control</kbd>+<kbd>t</kbd>
- the (msg) fan-outs will be replaced by (connected) [t a a] objects

# Installation

## Building
Build the external:

    make

If you have an unusual setup (and/or your Pd installation is at a place not
found by the compiler), you can parameterize the build. Try this first:

    make help


## Installing

TODO

     these instructions are generic and not necessarily correct

Put both the externals (`doublechord.pd_linux` or similar) and the GUI plugin
(`doublechord-plugin.tcl`) into a directory `doublechord-plugin`, and put that
into a place where Pd can find it.

     make install

E.g.

    $ ls ~/.local/lib/pd/extra/doublechord-plugin/
    ~/.local/lib/pd/extra/doublechord-plugin/doublechord.pd_linux
    ~/.local/lib/pd/extra/doublechord-plugin/doublechord-plugin.tcl

# BUGS

## none known
TODO

# AUTHORS

IOhannes m zmölnig

# LICENSE
`doublechord` is released under the Gnu GPL version 2 (or later).
See LICENSE.md for the full text of the GPLv2.

## Special license grant to Miller Puckette
I hereby grant Miller S. Puckette the exclusive right to include
`doublechord` into Pure Data (Pd) under the BSD 3-clause license under
which Pd is currently released.

Once it has been included into Pd it is of course re-distributable under
that license. Until then, the Gnu GPL v2 (or later) applies.
