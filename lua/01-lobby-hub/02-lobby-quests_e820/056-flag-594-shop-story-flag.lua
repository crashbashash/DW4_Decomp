-- gateclear.lua
-- Clears flag 594 if it is on and resets the stored gate stage to 'GateOff', so that no gate is remembered any more.
if be:FLGisOn(594) == 1 then
    be:FLGset(594, 0)
end
be:SYSsetGateStage("GateOff", -1)
