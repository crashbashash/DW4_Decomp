-- gbox03.lua
-- When box group 3 is finished, sets flag 273. The stage's start brings this box only while the flag is off, so it
-- does not stand there again on later visits.
be:FLGset(273, 1)
