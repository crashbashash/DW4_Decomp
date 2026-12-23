-- gbox07.lua
-- Runs when box group 7 of this stage (GBOX-07) is finished, that is when its only box is broken. Sets flag 163 (box
-- group 7 opened): start.lua puts this box into the stage only while the flag is off, so it does not stand there
-- again on later visits.
be:FLGset(163, 1)
