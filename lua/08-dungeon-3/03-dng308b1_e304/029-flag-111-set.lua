-- gbox04.lua
-- Runs when box group 4 is finished and sets flag 111. The stage's start script puts this box out only while that
-- flag is off, so it does not stand there again when the party comes back.
be:FLGset(111, 1)
