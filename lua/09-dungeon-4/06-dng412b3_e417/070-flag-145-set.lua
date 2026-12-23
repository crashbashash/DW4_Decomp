-- gbox20.lua
-- Runs when box group 20 is finished, that is, when its only box, with something in it, is broken. Sets flag 145 (box
-- group 20 finished): the stage's setup in start.lua starts the group only while it is off, so this box does not
-- stand there again on the next visit.
be:FLGset(145, 1)
