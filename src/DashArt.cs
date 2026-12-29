using System;
using System.Drawing;
using System.Drawing.Imaging;
public class DashArt {
 static double Box(double x,double y,double a,double b,double r=0){
  x=Math.Abs(x)-a+r;y=Math.Abs(y)-b+r;
  return Math.Min(Math.Max(x,y),0)+Math.Sqrt(Math.Max(0,x)*Math.Max(0,x)+Math.Max(0,y)*Math.Max(0,y))-r;
 }
 static double Seg(double x,double y){return Math.Max(Math.Abs(y)-13.8,(Math.Abs(x)+Math.Abs(y)-59)*.707);}
 static int[] masks={63,6,91,79,102,109,125,7,127,111,0};
 static int[] heights={64,72,82,94,109,127,151,177,207,238};
 static double Line(double x,double y,double a,double b,double c,double d){
  x-=a;y-=b;c-=a;d-=b;double t=Math.Max(0,Math.Min(1,(x*c+y*d)/(c*c+d*d)));
  x-=t*c;y-=t*d;return Math.Sqrt(x*x+y*y)-3;
 }
 static double Icon(double x,double y,bool fuel){
  if(fuel){
   double v=Math.Max(Box(x+9,y,15,22,3),-Box(x+9,y+10,9,7));
   return Math.Min(v,Math.Min(Box(x+9,y-22,20,3),Math.Min(Line(x,y,5,0,19,12),Math.Min(Line(x,y,19,12,19,-8),Math.Min(Line(x,y,19,-8,10,-17),Line(x,y,19,12,12,12))))));
  }
  double body=Math.Min(Box(x,y-2,19,14,3),Math.Min(Box(x-21,y-2,7,11),Box(x+8,y+12,8,6)));
  double inside=Math.Min(Box(x,y-2,14,9),Box(x-21,y-2,2,6));
  return Math.Min(Math.Max(body,-inside),Math.Min(Box(x+8,y+22,12,2),Math.Min(Box(x+26,y-1,2,11),Box(x+22,y-1,4,2))));
 }
 public static void Bake(string path){
  for(int id=0;id<=56;id++){
   int n=id==50?8:id>=36?id-14:id;
   bool digit=n<22,day=n<11||(id>=36&&id<=50)||id>=54,icon=n>=32;
   int w=digit?220:icon?84:112,h=icon?84:286;
   using(Bitmap im=new Bitmap(w,h)){
    double[] seg=new double[7];
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
     double y=j+.5-h/2,x=i+.5-w/2,d=999;
     if(id>=51){
      int part=(id-51)%3;
      if(part==2)d=Box(x+y*.15,y,5.6,16,1);
      else{
       d=Math.Min(Box(x+9,y,3,16),Math.Min(Box(x,y+13,11,3),Box(x-1,y,9,2.6)));
       if(part==0)d=Math.Min(d,Box(x,y-13,11,3));
      }
     }else if(n==34){
      double body=Math.Max(Box(x,y,15,25,7),-Box(x,y,9,19,3));
      d=Math.Min(body,Math.Min(Line(Math.Abs(x),y,14,-10,27,3),Box(x,y+8,11,3)));
     }else if(n==35){
      double u=Math.Abs(x);
      double wall=Math.Min(Line(u,y,16,-21,23,0),Line(u,y,23,0,18,18));
      d=Math.Min(wall,Math.Min(Box(x,y-18,21,3),Math.Min(Box(x,y+7,3,11,2),Box(x,y-9,3,3,2))));
     }else if(icon)d=Icon(x,y,n==32);
     else if(!digit){double half=heights[n-22]*.5;d=Box(x+(y+116)*.145,y-116+half,14.5,half,7);}
     else{
      x+=y*.145;
      seg[0]=Seg(x,y+102);seg[1]=Seg((y+51)*1.17,x-60);seg[2]=Seg((y-51)*1.17,x-60);
      seg[3]=Seg(x,y-102);seg[4]=Seg((y-51)*1.17,x+60);seg[5]=Seg((y+51)*1.17,x+60);seg[6]=Seg(x,y);
      for(int k=0;k<7;k++)if((masks[n%11]&(1<<k))!=0)d=Math.Min(d,seg[k]);
     }
     double dist=Math.Max(0,d),core=Math.Max(0,Math.Min(1,.5-d));
     double glow=day?0:.232*Math.Exp(-dist*dist/(icon?28:130))+.08*Math.Exp(-dist*dist/(icon?85:390));
     int v=255;
     double alpha=day?core:core+(1-core)*glow;
     im.SetPixel(i,j,Color.FromArgb((int)(255*alpha),v,v,v));
    }
    if(day && id!=50){
     using(Bitmap mask=(Bitmap)im.Clone()){
      for(int j=0;j<h;j++)for(int i=0;i<w;i++){
       int dx=icon?3:5,dy=icon?4:7;
       double a=mask.GetPixel(i,j).A/255.0;
       if(a==1)continue;
       double shadow=0;
       for(int u=-2;u<=2;u++)for(int v=-2;v<=2;v++){
        int sx=i-dx+u,sy=j-dy+v;
        if(sx>=0&&sy>=0&&sx<w&&sy<h)shadow+=mask.GetPixel(sx,sy).A;
       }
       double total=a+(1-a)*.72*shadow/(25*255);
       int value=total>0?(int)(255*a/total):0;
       im.SetPixel(i,j,Color.FromArgb((int)(255*total),value,value,value));
      }
     }
    }
    im.Save(System.IO.Path.Combine(path,id+".png"),ImageFormat.Png);
   }
  }
 }
}





