-- gbox06.lua
-- When box group 6 (GBOX-06, one box with something in it) is finished, sets flag 119 (box group 6 finished).
-- start.lua puts this box out only while the flag is off, so it does not stand there again when the stage is next
-- entered.
be:FLGset(119, 1)
