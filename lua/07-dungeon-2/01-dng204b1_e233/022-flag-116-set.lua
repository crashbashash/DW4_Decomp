-- gbox03.lua
-- When box group 3 (GBOX-03, one box with something in it) is finished, sets flag 116 (box group 3 finished).
-- start.lua puts this box out only while the flag is off, so it does not stand there again when the stage is next
-- entered.
be:FLGset(116, 1)
