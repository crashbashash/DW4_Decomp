-- gbox07.lua
-- When box group 7 (GBOX-07, one box with something in it) is finished, sets flag 120 (box group 7 finished).
-- start.lua puts this box out only while the flag is off, so it does not stand there again on later visits. What the
-- box holds is not shown in the scripts; it is in the stage's generator files.
be:FLGset(120, 1)
