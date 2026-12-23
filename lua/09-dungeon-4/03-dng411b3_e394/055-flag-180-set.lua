-- gbox24.lua
-- Runs when box group 24 of this stage (GBOX-24) is finished, that is when its only box is broken. Sets flag 180 (box
-- group 24 opened): start.lua puts this box into the stage only while the flag is off, so it does not stand there
-- again on later visits.
be:FLGset(180, 1)
