-- gbox13.lua
-- Runs when box group 13 is finished and sets flag 169 (box group 13 opened). start.lua puts this box into the stage
-- only while the flag is off, so it does not stand there again on a later visit. Where it stands and what is in it is
-- not known from the scripts.
be:FLGset(169, 1)
