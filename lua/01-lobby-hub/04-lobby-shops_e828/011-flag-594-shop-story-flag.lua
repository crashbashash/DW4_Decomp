-- junkexit.lua
-- Runs when the junk shop is left and sets flag 594 (shop story flag), which Metete's talk in this stage checks to
-- choose what is said.
be:FLGset(594, 1)
