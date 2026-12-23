-- gbox06.lua
-- Runs when box group 6 is finished and sets flag 144. The stage's start (start.lua) places the group only while this
-- flag is off, so the opened box does not stand there again. What is in it is in the stage's generator files, one for
-- each difficulty.
be:FLGset(144, 1)
