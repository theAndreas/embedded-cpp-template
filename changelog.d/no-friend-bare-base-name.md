patch

`house-no-friend` takes the bare name of a class's CRTP base. A patch version: a project has
nothing to do, and one that wrote a `using` alias only for the check may drop it.

- **A CRTP base befriended by its bare name passes:** CodingStyle C-12 lets a class befriend its
  own CRTP base, and the check took it written with its arguments or through an alias, but not by
  the bare name of the base's template, `friend class Overlay;`. The base's injected name, which
  the class inherits, makes that the very specialization the class derives from, so it is the
  same friend; the check now compares it with the class's direct bases. Wordclock met it in 19
  classes, its command parsers and overlays. A bare name whose base is another class's, or a base
  of a base, is still reported. A variadic base, whose arguments hold the class in a parameter
  pack, passes by either spelling.
