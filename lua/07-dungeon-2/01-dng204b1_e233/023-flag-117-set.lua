-- gbox04.lua
-- When box group 4 (GBOX-04, one box with something in it) is finished, sets flag 117 (box group 4 finished).
-- start.lua puts this box out only while the flag is off, so it does not stand there again when the stage is next
-- entered.
be:FLGset(117, 1)
