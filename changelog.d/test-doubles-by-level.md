patch

What a unit test fakes is one rule in testing.md, not two. TS-34 faked whatever has a state,
a collaborator handed in among them; TS-41 used the real thing unless it has a time, a memory or
hardware of its own. Now both say the same: a unit test uses each part of the code it works with
as it is, a class with a state of its own too, and a fake only for the clock, the hardware or a
memory beyond the RAM, as an EEPROM. The table of the levels says so for the unit level.

For an Arduino project TS-34 and the table also name the mock of the core at every level, as the
code calls the core directly; a fake stands only for what the code is handed.

On the update: nothing to do. A unit test that fakes a part of the code without time or hardware
can use the real part when it is next touched.
