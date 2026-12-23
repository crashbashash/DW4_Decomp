-- gbox13.lua
-- Runs when box group 13 (GBOX-13, one box with something in it) is finished. Sets flag 196, which records this: the
-- stage's start script puts this box out only while the flag is off, so it does not stand there again on the next
-- visit. Where it stands is not known.
be:FLGset(196, 1)
