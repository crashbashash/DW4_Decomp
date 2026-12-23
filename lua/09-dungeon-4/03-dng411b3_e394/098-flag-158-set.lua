-- gbox02.lua
-- Runs when box group 2 of this stage (GBOX-02) is finished, that is when its one box is broken. Sets flag 158, which
-- start.lua asks for when the stage is loaded: it places the group only while the flag is off, so this opened box
-- does not stand there again.
be:FLGset(158, 1)
