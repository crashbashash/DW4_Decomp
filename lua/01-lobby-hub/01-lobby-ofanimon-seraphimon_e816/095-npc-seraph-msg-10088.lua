-- n_seraph_00.lua
-- Talk with Seraphimon in the lobby, started by hit_n_seraph.lua when a player talks to him. His lines follow the
-- chapter: flag 3 (Death Valley's boss is beaten), 4 (Dry Land is open), 5 (Venom Jungle is open), 6 (Machine Pit is
-- open) or 86 (main story cleared). It also sets flags 0, 82 and 85; of these only 85 is asked for in this stage,
-- here.

-- Chapter Dry Land is open. The talk depends on flag 68 (BelialVamdemon defeated) and flag 334, which is set in the
-- talk with Ofanimon.
if be:FLGisOn(4) == 1 then
    if be:FLGisOn(68) == 0 then
        funcOpenMessage("talk", "n_seraph", "セラフィモン")
        mswk10088 = "TALKFONT02/font00/I<454>"
        funcOneMessage(mswk10088)
        mswk10089 = "TALKFONT02/font00/I<455>"
        funcOneMessage(mswk10089)
        funcCloseMessage("talk", "n_seraph", "セラフィモン")
        be:DMrun()
        -- Flag 0: no script of this stage asks for it; what it stands for is not known.
        be:FLGset(0, 1)
    -- BelialVamdemon is beaten, but flag 334 is still off: he praises the players and sends them to report to
    -- Ofanimon.
    elseif be:FLGisOn(68) == 1 and be:FLGisOn(334) == 0 then
        funcOpenMessage("talk", "n_seraph", "セラフィモン")
        mswk10090 = "TALKFONT02/font00/I<456>"
        funcOneMessage(mswk10090)
        mswk10091 = "TALKFONT02/font00/I<457>"
        funcOneMessage(mswk10091)
        funcCloseMessage("talk", "n_seraph", "セラフィモン")
        be:DMrun()
    -- Flag 334 is on: he advises building up the defenses and learning about the enemy.
    elseif be:FLGisOn(68) == 1 and be:FLGisOn(334) == 1 then
        funcOpenMessage("talk", "n_seraph", "セラフィモン")
        mswk10092 = "TALKFONT02/font00/I<458>"
        funcOneMessage(mswk10092)
        mswk10093 = "TALKFONT02/font00/I<459>"
        funcOneMessage(mswk10093)
        mswk10094 = "TALKFONT02/font00/I<460>"
        funcOneMessage(mswk10094)
        funcCloseMessage("talk", "n_seraph", "セラフィモン")
        be:DMrun()
        -- Flag 82: no script of this stage asks for it; what it stands for is not known.
        be:FLGset(82, 1)
    else
        -- The developers' warning that a case of the talk is missing; it shows nothing in the finished game.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Chapter Venom Jungle is open: he speaks of the enemy's true purpose and warns of high security.
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_seraph", "セラフィモン")
        mswk10095 = "TALKFONT02/font00/I<461>"
        funcOneMessage(mswk10095)
        mswk10096 = "TALKFONT02/font00/I<462>"
        funcOneMessage(mswk10096)
        funcCloseMessage("talk", "n_seraph", "セラフィモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Chapter Machine Pit is open: he explains why the way to the Main Core leads through the Machine Pit.
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_seraph", "セラフィモン")
        mswk10097 = "TALKFONT02/font00/I<463>"
        funcOneMessage(mswk10097)
        mswk10098 = "TALKFONT02/font00/I<464>"
        funcOneMessage(mswk10098)
        mswk10099 = "TALKFONT02/font00/I<465>"
        funcOneMessage(mswk10099)
        funcCloseMessage("talk", "n_seraph", "セラフィモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Main story cleared: he wonders about the part of the Royal Knights. Flag 85 remembers that the long version was
-- heard.
elseif be:FLGisOn(86) == 1 then
    if be:FLGisOn(85) == 0 then
        funcOpenMessage("talk", "n_seraph", "セラフィモン")
        mswk10100 = "TALKFONT02/font00/I<466>"
        funcOneMessage(mswk10100)
        mswk10101 = "TALKFONT02/font00/I<467>"
        funcOneMessage(mswk10101)
        mswk10102 = "TALKFONT02/font00/I<468>"
        funcOneMessage(mswk10102)
        mswk10103 = "TALKFONT02/font00/I<469>"
        funcOneMessage(mswk10103)
        funcCloseMessage("talk", "n_seraph", "セラフィモン")
        be:DMrun()
        be:FLGset(85, 1)
    -- From the second time on, a shorter version of the same thoughts.
    elseif be:FLGisOn(85) == 1 then
        funcOpenMessage("talk", "n_seraph", "セラフィモン")
        mswk10104 = "TALKFONT02/font00/I<470>"
        funcOneMessage(mswk10104)
        mswk10105 = "TALKFONT02/font00/I<469>"
        funcOneMessage(mswk10105)
        funcCloseMessage("talk", "n_seraph", "セラフィモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Death Valley's boss is beaten and Dry Land is not open yet: only the developers' placeholder texts are left here.
elseif be:FLGisOn(3) == 1 then
    if be:FLGisOn(4) == 0 then
        funcOpenMessage("talk", "n_seraph", "セラフィモン")
        mswk10106 = "TALKFONT02/font00/I<471>"
        funcOneMessage(mswk10106)
        mswk10107 = "TALKFONT02/font00/I<472>"
        funcOneMessage(mswk10107)
        funcCloseMessage("talk", "n_seraph", "セラフィモン")
        be:DMrun()
        be:FLGset(0, 1)
        -- The same flag set a second time; it has no further effect.
        be:FLGset(0, 1)
    -- Never reached: with flag 4 on, the first branch at the top has already been taken.
    elseif be:FLGisOn(4) == 1 then
        funcOpenMessage("talk", "n_seraph", "セラフィモン")
        mswk10108 = "TALKFONT02/font00/I<454>"
        funcOneMessage(mswk10108)
        mswk10109 = "TALKFONT02/font00/I<473>"
        funcOneMessage(mswk10109)
        funcCloseMessage("talk", "n_seraph", "セラフィモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
