-- gbox02.lua
-- When box group 2 (GBOX-02, one box with something in it) is finished, sets flag 115 (box group 2 finished).
-- start.lua puts this box out only while the flag is off, so it does not stand there again when the stage is next
-- entered.
be:FLGset(115, 1)
