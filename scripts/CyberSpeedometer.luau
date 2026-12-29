-- CyberSpeedometer | layout in reference pixels, at a 1080p game viewport.
local cfg={width=276,damageWarning=30,severe=25,right=48,bottom=48,low=20,critical=10,fullRPM=8000}
local ui=vise.ui
local textures={}
for n=0,56 do textures[n]="CyberSpeedometer/v25/"..n..".png" end
local sample,age,rev=nil,0,0
vise.events.on("cyberspeedometer.vehicle.v2",function(msg)
    if not msg or type(msg)~="table" or type(msg.speed)~="number" or type(msg.rpm)~="number" then sample=nil;rev=0;return end
    if not sample then rev=msg.rpm end
    sample=msg
    age=0
end)
local phone=vise.gameui and vise.gameui.phone
local blocked,waitPhone=false,0
local function phoneBusy()
    if not phone then return false end
    if phone.is_open then
        local ok,up=pcall(phone.is_open)
        if ok and up then return true end
    end
    if phone.call_state then
        local ok,c=pcall(phone.call_state)
        if ok and type(c)=="table" then
            return c.is_on_call==true or c.state=="ringing" or c.state=="connected"
        end
    end
    return false
end
local directions={"DPAD_RIGHT","DPAD_DOWN","DPAD_LEFT","DPAD_UP"}
local held={0,0,0,0}
local hideTime=0
vise.on_tick(function(dt)
    hideTime=math.max(0,hideTime-dt)
    if vise.input and vise.input.pad_is_down then
        for i,key in ipairs(directions) do
            held[i]=vise.input.pad_is_down(key) and held[i]+math.min(dt,.05) or 0
            if held[i]>=.18 then hideTime=.16 end
        end
    end
    if not sample then return end
    waitPhone=waitPhone-dt
    if waitPhone<=0 then blocked=phoneBusy();waitPhone=.05 end
    age=age+dt
    if age>.4 then sample=nil;rev=0;return end
    rev=rev+(sample.rpm-rev)*(1-math.exp(-dt*24))
end)
local function image(n,x,y,w,h,c,a)
    ui.draw_image(textures[n],x,y,w,h,c[1],c[2],c[3],a)
end
local white,ice,red,amber,critical,grey={1,1,1},{.84,.94,1},{1,.075,.24},{1,.39,0},{1,.04,.03},{.56,.58,.61}
local function render()
    if not sample or blocked or hideTime>0 then return end
    local w,h=ui.viewport_size()
    if not w or not h or w<64 or h<64 then return end
    local scale=math.min(h/1080,w/1440)
    local s=cfg.width*scale/1064
    local x=w-cfg.right*scale-1064*s
    local y=h-cfg.bottom*scale-232*s
    local fill=math.max(0,math.min(10,rev*10/cfg.fullRPM))
    local offset=sample.night and 0 or 14
    local light=sample.night and ice or white
    for i=0,9 do
        local level=math.max(0,math.min(1,fill-i))
        local color=i>=6 and red or light
        image(22+offset+i,x+(30+52*i-56)*s,y-27*s,112*s,286*s,color,.12+.88*level)
    end
    for i=0,2 do image(50,x+(520+i*168)*s,y-27*s,220*s,286*s,grey,.34) end
    local v=math.floor(math.min(999,math.max(0,sample.speed))+.5)
    for i=0,2 do
        local power=10^(2-i)
        if i==2 or v>=power then
            local digit=math.floor(v/power)%10
            image(digit+(sample.night and 11 or 0),x+(520+i*168)*s,y-27*s,220*s,286*s,light,1)
        end
    end
    local function warning(id,slot,color)
        image(id+offset,x+(787+69*slot)*s,y-101*s,82*s,82*s,color,1)
    end
    local fuel=sample.fuel
    if type(fuel)=="number" and fuel>=0 then
        local t=sample.night and 51 or 54
        image(t,x+552*s,y-102*s,84*s,84*s,light,1)
        for i=0,8 do
            local fillFraction=math.max(0,math.min(1,fuel*.09-i))
            image(t+2,x+(578+17*i)*s,y-102*s,84*s,84*s,light,.19+.81*fillFraction)
        end
        image(t+1,x+740*s,y-102*s,84*s,84*s,light,1)
        if fuel<=cfg.low then warning(32,0,fuel<=cfg.critical and critical or amber) end
    end
    local health=sample.health or 100
    local damage=sample.damage or -1
    if health<=cfg.severe then warning(33,1,critical)
    elseif damage>=cfg.damageWarning and health<95 or damage<0 and health<=100-cfg.damageWarning then
        warning(33,1,amber)
    end
    if sample.flat then warning(35,2,amber) end
    if sample.door then warning(34,3,amber) end
end
local warned=false
ui.on_hud(function()
    if not sample then return end
    local ok,err=pcall(render)
    if not ok and not warned then warned=true;vise.log("[Cyber Speedometer] "..tostring(err)) end
end)
vise.log("[Cyber Speedometer] 0.2.5 HUD ready")







