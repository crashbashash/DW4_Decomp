-- hit_g_consolez03.lua
-- Runs when the console is hit. While flag 56 (the console has power) is off, a message says that the service is
-- stopped and which levers and main power to turn on. Once it is on, the hit sets flag 57 (console used), switches
-- the console on and opens the hatch to the Dread Note service. No script of this stage sets flag 56.

-- The console does not turn towards the one who hit it.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
-- No power yet: only the message about the seven transmitter levers and the main power.
if be:FLGisOn(56) == 0 then
    if be:DMgetCount() == 0 then
        -- The message window is for the player who hit the console.
        g_messPlayerNo = be:BLTgetShootRamNo()
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        -- That player stands still first; then all players are stopped.
        be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
        be:DMchkSD("PLAYER", playerName, shootRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
        be:sd("PLAYER", nil, -1, "OFCTRL")
        funcOpenMessage("mess")
        mswk62014 = "TALKFONT01/font00/I<15>"
        funcOneMessage(mswk62014)
        funcCloseMessage("mess")
        be:DMrun()
    end
-- Power is on and the console has HP left, that is, it has not been used yet.
elseif be:FLGisOn(56) == 1 and be:MDLgetHp() > 0 then
    -- Not damage from the blow: the HP serve as the mark that the console is used, so that it works only once.
    be:MDLaddHp(-100)
    -- Flag 57: the console is used. start.lua then shows console and hatch as already switched on at later visits.
    be:FLGset(57, 1)
    if be:DMgetCount() == 0 then
        g_messPlayerNo = be:BLTgetShootRamNo()
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
        be:DMchkSD("PLAYER", playerName, shootRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
        be:sd("PLAYER", nil, -1, "OFCTRL")
        -- The console goes on, and a message reports the login and that the hatch is opening.
        be:DMsetSD("MODELCTRL", "g_consolez03", 0, "SQ_SWON")
        funcOpenMessage("mess")
        mswk64008 = "TALKFONT01/font00/I<16>"
        funcOneMessage(mswk64008)
        funcCloseMessage("mess")
        -- Opens the hatch, the model g_breakdoorz03. Where it leads is not shown here.
        be:DMsetSD("MODELCTRL", "g_breakdoorz03", 0, "SQ_SWON")
        be:DMrun()
    end
end
