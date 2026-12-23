-- gene04.lua
-- Runs when enemy group 4 is finished: restarts it while the tower g_d2dktower stands (flag 137 off) and the mummy
-- stock lasts, otherwise sets flag 123 to end it. If the players' kills have reached the stage's target, it also sets
-- flag 144 (target reached), stops the quest timer for good and shows a message.

-- Flag 137: the tower is destroyed. g_mummyStock is how many more restarts groups 4, 13 and 14 have together;
-- start.lua sets it to 30.
if be:FLGisOn(137) ~= 1 and g_mummyStock > 0 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-04", 1)
    g_mummyStock = g_mummyStock + -1
else
    -- Flag 123: group 4 is over, and matg03.lua no longer starts it. Destroying the tower sets it too.
    be:FLGset(123, 1)
end
local local_0
local total = 0
-- Counters 3 to 6 are the kills of players 1 to 4, also shown on the screen.
for counterNo = 3, 6 do
    total = total + be:COUNTERget(counterNo)
end
-- g_enemyAmount is the number of kills the quest asks for; start.lua sets it to 302.
if total >= g_enemyAmount then
    -- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene waits until it
    -- is gone.
    if be:DMgetCount() == -1 then
        be:sd("SUBWND", nil, -1, "REMOVE")
        be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
    end
    -- Flag 144: target reached. From now on first.lua keeps the timer stopped, and Guilmon's talk and the exit
    -- matz02.lua no longer restart it.
    be:FLGset(144, 1)
    -- The quest timer blinks while the message is shown; all models stand still.
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_BLINK")
    be:sd("MODELCTRL", nil, -1, "OFCTRL")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    -- State of the message window, set anew before each message. The stage's function library, func.lua, reads
    -- g_talk.
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    -- Three waits: until the window is there, until it begins to open, until it is fully open.
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    -- The message for reaching the target: all enemies were defeated, return to the lobby for a reward. start.lua
    -- sets the text.
    funcOneMessage(mswk61007)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
    -- The timer stops for good; the players can go on moving in the stage.
    be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_STOP", 60)
    be:DMrun()
end
