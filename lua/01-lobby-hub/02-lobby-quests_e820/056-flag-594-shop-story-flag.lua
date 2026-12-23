-- gateclear.lua
-- Closes the Terminal's return gate: forgets the stage and entrance it led back to, so that the area script mate02 in
-- the lobby has nowhere to take the party. Also clears flag 594, known only as a shop story flag; no other script of
-- this stage asks for it. What calls this script, and why the gate is closed at that moment, is not known.
if be:FLGisOn(594) == 1 then
    be:FLGset(594, 0)
end
be:SYSsetGateStage("GateOff", -1)
