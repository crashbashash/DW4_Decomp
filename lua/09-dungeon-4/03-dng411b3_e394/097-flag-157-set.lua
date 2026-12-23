-- gbox01.lua
-- Runs when box group 1 of this stage (GBOX-01) is finished, that is when its one box is broken. Sets flag 157, which
-- start.lua asks for when the stage is loaded: it places the group only while the flag is off, so the opened box does
-- not stand there again.
be:FLGset(157, 1)
