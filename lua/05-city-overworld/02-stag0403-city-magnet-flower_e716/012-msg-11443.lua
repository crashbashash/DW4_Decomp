-- n_recorder_00.lua
-- Shows the seven pages of message of recorder 0, started when a player hits (talks to) that recorder.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11443 = "TALKFONT01/font00/I<10>"
        funcOneMessage(mswk11443)
        mswk11444 = "TALKFONT01/font00/I<11>"
        funcOneMessage(mswk11444)
        mswk11445 = "TALKFONT01/font00/I<12>"
        funcOneMessage(mswk11445)
        mswk11446 = "TALKFONT01/font00/I<13>"
        funcOneMessage(mswk11446)
        mswk11447 = "TALKFONT01/font00/I<14>"
        funcOneMessage(mswk11447)
        mswk11448 = "TALKFONT01/font00/I<15>"
        funcOneMessage(mswk11448)
        mswk11449 = "TALKFONT01/font00/I<16>"
        funcOneMessage(mswk11449)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
