#include <windows.h>
#include <atomic>
#include <cstdio>
#include "natives.h"
#include "vise.h"
#include "menus.h"
#include "readings.h"
static std::atomic<const vise_host_api_v1*> api{nullptr};
VISE_PLUGIN_ENTRY(const vise_host_api_v1* host,vise_plugin_info_v1* info){
 if(!host||!info||host->abi_major!=1||host->abi_minor<3||
    host->size<offsetof(vise_host_api_v1,emit_event)+sizeof(host->emit_event)||!host->emit_event)
    return VISE_ERR_ABI_MISMATCH;
 *info={sizeof(*info),1,3,{"Cyber Speedometer",17},{"0.2.4",5},{"Cyber Speedometer",17}};
 api.store(host);return VISE_OK;
}
VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1*){api.store(nullptr);}
static void publish(const vise_host_api_v1* host,const char* json){
 constexpr char event[]="cyberspeedometer.vehicle.v2";
 host->emit_event(host->ctx,{event,sizeof(event)-1},{json,static_cast<uint32_t>(strlen(json))},VISE_EVENT_EMIT_DEFERRED);
}
static bool driverVehicle(const vise_host_api_v1* host,unsigned char* base,Entity& car){
 DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);
 if(pid!=GetCurrentProcessId()||!CAM::IS_SCREEN_FADED_IN()||menus::screen(base))return false;
 int32_t menu=0;
 if(host->is_menu_open)host->is_menu_open(host->ctx,&menu);
 if(menu)return false;
 auto ped=PLAYER::PLAYER_PED_ID();
 if(!ped.valid()||!PED::IS_PED_IN_ANY_VEHICLE(ped,FALSE,FALSE,FALSE))return false;
 car=PED::GET_VEHICLE_PED_IS_USING(ped,FALSE);
 if(!car.valid()||!vh::invoke<BOOL>(0xD33613CFE552CF8Aull,car))return false;
 if(CAM::_0x6BA55EF6A2A154F5()||CAM::IS_FIRST_PERSON_CAMERA_ACTIVE(TRUE,TRUE,TRUE)||
    CAM::IS_CINEMATIC_FIRST_PERSON_VEHICLE_INTERIOR_CAM_RENDERING()||
    vh::invoke<BOOL>(0x7030AF245D52AA90ull,ped)||vh::invoke<BOOL>(0xE2EB7E2EB1B8BA6Cull,ped)||
    PED::IS_PED_RUNNING_MOBILE_PHONE_TASK(ped,FALSE))return false;
 auto c=CAM::GET_FINAL_RENDERED_CAM_COORD(),p=ENTITY::GET_ENTITY_COORDS(ped,FALSE);
 float dx=c.x-p.x,dy=c.y-p.y,dz=c.z-p.z;
 if(dx*dx+dy*dy+dz*dz<1.21f)return false;
 return car.valid()&&PED::IS_PED_SITTING_IN_VEHICLE(ped,car)&&VEHICLE::GET_PED_IN_VEHICLE_SEAT(car,-1)==ped;
}
static void run(){
 constexpr uint64_t units=0x45ADEEF5A743238Aull,petrol=0x9D3825FF88C2ACF0ull;
 auto base=static_cast<unsigned char*>(getGameBase());
 WAIT(0);
 if(!base||!nativeExists(units)||!nativeExists(petrol)){
  logLine("CyberSpeedometer: unsupported build or missing natives");
  for(;;)WAIT(1000);
 }
 logLine("Cyber Speedometer 0.2.4 ready");
 Entity last{};bool visible=false,metric=false;
 ULONGLONG nextFuel=0,nextSend=0,nextTrace=0;
 constexpr uint64_t angle=0x098A5D55219FEBD4ull,burst=0xF6EEA69D3C3FC26Aull;
 const bool canDoor=nativeExists(angle),canTyre=nativeExists(burst);
 bool open=false,flat=false;
 constexpr uint64_t damageLevel=0xC26C7E69CF94CBB1ull;
 const bool canDamage=nativeExists(damageLevel);
 int damage=-1;
 int fuel=-1;bool night=false;float health=1;
 for(;;){
  WAIT(0);
  auto host=api.load();if(!host)continue;
  auto now=GetTickCount64();if(now<nextSend)continue;
  nextSend=now+15;
  Entity car{};
  if(!driverVehicle(host,base,car)){
   if(visible)publish(host,"false");
   visible=false;last={};nextSend=now+75;continue;
  }
  if(car!=last){last=car;nextFuel=nextTrace=0;fuel=-1;}
  float speed=ENTITY::GET_ENTITY_SPEED(car);
  float rpm=VEHICLE::GET_VEHICLE_ENVEFF_SCALE(car);
  if(!std::isfinite(rpm)||rpm<0||rpm>50000)rpm=0;
  if(now>=nextFuel){
   nextFuel=now+250;
   flat=canTyre&&vh::invoke<BOOL>(burst,car)!=FALSE;
   open=false;
   if(canDoor){
    constexpr int doors[]={0,1,2,3,5};
    for(int id:doors){
     float fraction=vh::invoke<float>(angle,car,id);
     if(fraction>.02f&&fraction<=1.05f){open=true;break;}
    }
   }
   night=vh::invoke<BOOL>(0xB7F7404E9EBEE732ull)!=FALSE;
   health=VEHICLE::GET_VEHICLE_ENGINE_HEALTH(car);
   if(!std::isfinite(health))health=1;
   float severity=canDamage?vh::invoke<float>(damageLevel,car):-1.f;
   damage=std::isfinite(severity)&&severity>=0&&severity<=1?int(severity*100+.5f):-1;
   metric=vh::invoke<BOOL>(units)!=FALSE;
   alignas(16) float cap[4]={-1},level[4]={-1};
   vh::invoke<void>(petrol,car,cap+0,level+0);
   fuel=fuelPercent(cap[0],level[0]);
   if(now>=nextTrace){
    char trace[200];
    sprintf_s(trace,"CyberSpeedometer %s %.2f m/s, %.0f rpm, tank %.3f / %.3f (%d percent) engine health %.3f damage %.3f",metric?"metric":"imperial",speed,rpm,level[0],cap[0],fuel,health,severity);
    logLine(trace);nextTrace=now+10000;
   }
  }
  int value=speedDisplay(speed,metric);
  if(value<0)continue;
  char buf[192];sprintf_s(buf,"{\"speed\":%d,\"fuel\":%d,\"rpm\":%d,\"metric\":%s,\"night\":%s,\"health\":%d,\"door\":%s,\"flat\":%s,\"damage\":%d}",value,fuel,int(rpm+.5f),metric?"true":"false",night?"true":"false",int(fmax(0.,fmin(1.,health))*100+.5),open?"true":"false",flat?"true":"false",damage);
  publish(host,buf);visible=true;
 }
}
BOOL APIENTRY DllMain(HMODULE module,DWORD reason,LPVOID){
 if(reason==DLL_PROCESS_ATTACH)scriptRegister(module,run);
 else if(reason==DLL_PROCESS_DETACH)scriptUnregister(module);
 return TRUE;
}








