-- gbox04.lua
-- Runs when box group 4 of this stage (GBOX-04) is finished, that is when its only box is broken. Sets flag 160 (box
-- group 4 opened): start.lua puts this box into the stage only while the flag is off, so it does not stand there
-- again on later visits.
be:FLGset(160, 1)
