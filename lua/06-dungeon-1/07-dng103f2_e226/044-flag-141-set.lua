-- gbox03.lua
-- Runs when box group 3, a single box, is finished and sets flag 141. The stage's start (start.lua) places this box
-- only while this flag is off, so the opened box does not stand there again. What is in it is in the stage's
-- generator files, one for each difficulty.
be:FLGset(141, 1)
