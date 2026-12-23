-- gbox25.lua
-- Runs when box group 25 of this stage (GBOX-25) is finished, that is when its only box is broken. Sets flag 181 (box
-- group 25 opened): start.lua puts this box into the stage only while the flag is off, so it does not stand there
-- again on later visits.
be:FLGset(181, 1)
