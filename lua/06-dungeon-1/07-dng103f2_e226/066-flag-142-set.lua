-- gbox04.lua
-- Runs when box group 4 is finished and sets flag 142. The stage's start (start.lua) places the group only while this
-- flag is off, so the opened box does not stand there again. What is in it is in the stage's generator files, one for
-- each difficulty.
be:FLGset(142, 1)
