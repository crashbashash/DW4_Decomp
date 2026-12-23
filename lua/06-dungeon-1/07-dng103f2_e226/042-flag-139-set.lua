-- gbox01.lua
-- Runs when box group 1, a single box, is finished and sets flag 139. The stage's start (start.lua) places this box
-- only while this flag is off, so the opened box does not stand there again. What is in it is in the stage's
-- generator files, one for each difficulty.
be:FLGset(139, 1)
