-- gbox05.lua
-- When box group 5 (GBOX-05, one box with something in it) is finished, sets flag 118 (box group 5 finished).
-- start.lua puts this box out only while the flag is off, so it does not stand there again when the stage is next
-- entered.
be:FLGset(118, 1)
