-- gbox11.lua
-- Runs when box group 11 (GBOX-11, one box with something in it) is finished. Sets flag 194, which records this: the
-- stage's start script puts this box out only while the flag is off, so it does not stand there again on the next
-- visit. Where it stands is not known.
be:FLGset(194, 1)
