-- gbox01.lua
-- When box group 1 (GBOX-01, one box with something in it) is finished, sets flag 114 (box group 1 finished).
-- start.lua puts this box out only while the flag is off, so it does not stand there again when the stage is next
-- entered.
be:FLGset(114, 1)
