-- gbox05.lua
-- Runs when box group 5 of this stage (GBOX-05) is finished, that is when its only box is broken. Sets flag 161 (box
-- group 5 opened): start.lua puts this box into the stage only while the flag is off, so it does not stand there
-- again on later visits.
be:FLGset(161, 1)
