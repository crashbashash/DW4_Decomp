-- gbox06.lua
-- Runs when box group 6 of this stage (GBOX-06) is finished, that is when its only box is broken. Sets flag 162 (box
-- group 6 opened): start.lua puts this box into the stage only while the flag is off, so it does not stand there
-- again on later visits.
be:FLGset(162, 1)
