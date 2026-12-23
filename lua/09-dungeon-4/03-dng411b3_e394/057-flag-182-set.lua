-- gbox26.lua
-- Runs when box group 26 of this stage (GBOX-26) is finished, that is when its only box is broken. Sets flag 182 (box
-- group 26 opened): start.lua puts this box into the stage only while the flag is off, so it does not stand there
-- again on later visits.
be:FLGset(182, 1)
