-- gbox03.lua
-- Runs when box group 3 of this stage (GBOX-03) is finished, that is when its single box is broken. Sets flag 159
-- (box group 3 opened): start.lua puts this box into the stage only while the flag is off, so it does not stand there
-- again on later visits.
be:FLGset(159, 1)
