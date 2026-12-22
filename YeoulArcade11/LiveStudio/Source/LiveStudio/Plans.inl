// Exhibits 05 and 06. Exhibition requests and discrete rain parcels use
// the same deterministic seeds for retries and independent game state.
struct FPlans
{
    // Expanding circles for settled points, ellipses for rain hitting a tile.
    static void Ring(FDesk& D,float U,float V,float RX,float RY,uint32 Color,float Width,float Alpha)
    {
        const int32 Segments=RX>32.f?32:14;
        float AX=U+RX, AY=V;
        for(int32 J=1;J<=Segments;++J)
        {
            float A=2.f*PI*J/Segments;
            float BX=U+RX*FMath::Cos(A), BY=V+RY*FMath::Sin(A);
            D.Line(AX,AY,BX,BY,Color,Width,Alpha);
            AX=BX; AY=BY;
        }
    }

    static float F01(float V) { return FMath::Clamp(V,0.f,1.f); }
    static void Tree(FDesk& D,float X,float Y,float Z,int32 Kind)
    {
        D.Line(X,Y,X+Z*.47f,Y+Z*.13f,0x356C58,Z*.38f,.26f);
        D.Rect(X-Z*.063f,Y-Z*.53f,Z*.126f,Z*.54f,0x6C5344);
        if(Kind%4==0)
        {
            D.Poly({{X-Z*.41f,Y-Z*.23f},{X,Y-Z*1.43f},{X+Z*.41f,Y-Z*.23f}},0x23645D);
            D.Poly({{X-Z*.41f,Y-Z*.23f},{X,Y-Z*1.43f},{X,Y-Z*.23f}},0x399475);
        }
        else
        {
            D.Disc(X,Y-Z*.67f,Z*.49f,Kind%4==1?0xCB763D:0x28795A);
            D.Disc(X-Z*.07f,Y-Z*.75f,Z*.44f,Kind%4==1?0xF6BE59:0x58AA68);
            D.Disc(X-Z*.18f,Y-Z*.88f,Z*.20f,Kind%4==1?0xFFD688:0x85C474);
        }
    }
    static void House(FDesk& D,float X,float Y,float S,uint32 Roof,int32 Floors)
    {
        // Sunlit wall, side street and folded roof.
        float H=(.41f*Floors+.16f)*S, Top=Y-H, Side=X+.6f*S;
        D.Poly({{X-S*.8f,Y},{X+S*.68f,Y},{X+S*1.26f,Y-.33f*S},{X-S*.26f,Y-.33f*S}},0x527765,.45f);
        D.Rect(X-S*.75f,Top,S*1.35f,H,0xFFF3D9);
        D.Poly({{Side,Y},{Side+.36f*S,Y-.24f*S},{Side+.36f*S,Top-.24f*S},{Side,Top}},0xCEAD93);
        D.Poly({{Side,Top},{Side+.36f*S,Top-.24f*S},{Side+.18f*S,Top-.54f*S}},0xDDBFA1);
        for(int32 J=0;J<Floors;J++)
        {
            float Row=Y-(.38f+.41f*J)*S;
            for(int32 I=0;I<4;I++)
            {
                float Left=X+(-.63f+.30f*I)*S;
                D.Rect(Left,Row,S*.16f,S*.22f,0x315063);
                D.Rect(Left,Row,S*.16f,S*.06f,0x82AFBA);
            }
            D.Rect(Side+.12f*S,Row-.11f*S,S*.12f,S*.2f,0x615F61);
        }
        D.Poly({{X-.82f*S,Top+.03f*S},{X+.63f*S,Top+.03f*S},{X+.79f*S,Top-.57f*S},{X-.65f*S,Top-.57f*S}},Roof);
        D.Line(X-.66f*S,Top-.57f*S,X+.79f*S,Top-.57f*S,0xF9E4BA,2);
        D.Rect(X-.42f*S,Top-.73f*S,S*.17f,S*.35f,0x975C43);
        D.Rect(X-.46f*S,Top-.74f*S,S*.25f,S*.07f,0xFFC787);
    }
    static constexpr uint32 GalleryColors[6]={0x74E0D9,0xFFD372,0x5CDBFF,0xFA97CD,0xA8EB8B,0xC4AEFF};
    static const TCHAR* Exhibit(int I){
        static const TCHAR* Titles[]={TEXT(""),TEXT("등대"),TEXT("돛단배"),TEXT("나비"),TEXT("숲"),TEXT("달")};
        return Titles[I];
    }
    static void PrintWork(FDesk& D,int Id,float X,float Y,float S,float Phase){
        const float B=FMath::Sin(Phase*2.1f);
        const uint32 White=0xFFF1CE,Navy=0x152237,Accent=GalleryColors[Id];
        auto R=[&](float U,float V,float W,float H,uint32 C){D.Rect(X+U*S,Y+V*S,W*S,H*S,C);};
        auto O=[&](float U,float V,float H,uint32 C){D.Disc(X+U*S,Y+V*S,H*S,C);};
        auto T=[&](float U,float V,float A,float H,float M,float N,uint32 C){
            D.Tri(D.Pt(X+U*S,Y+V*S),D.Pt(X+A*S,Y+H*S),D.Pt(X+M*S,Y+N*S),Ink112(C));};
        R(-51,-42,102,84,Accent);R(-48,-39,96,78,Navy);
        if(Id==1||Id==2){
            R(-48,-39,96,78,Id==1?0xBB5D52:0x358FA7);
            O(23,-15,16,0xFFE395);R(-48,10,96,29,0x19546B);
            if(Id==1){
                T(-48,24,-14,4,30,24,0x172B44);
                T(-26,13,-18,-25,-10,13,White);T(-10,13,-18,-25,-2,13,White);
                R(-21,-6,13,6,0xDF4439);R(-25,-23,22,10,Navy);R(-20,-22,12,7,Accent);
                T(-28,-23,-14,-33,0,-23,Navy);T(-9,-19,48,-27+4*B,48,-10+4*B,0xFFDF78);
            }else{
                R(-6,-31+B,2,47,Navy);T(-9,9+B,-9,-29+B,-35,9+B,White);
                T(-2,-26+B,-2,9+B,24,9+B,0xFE9772);R(-34,12+B,62,7,Navy);
                T(-30,19+B,28,19+B,19,25+B,Navy);R(-24,18+B,44,6,Navy);
            }
            for(int J=0;J<5;J++)R(-43+J*16+3*B,27+J%2*5,11,2,0x82DAD6);
        }else if(Id==3){
            for(int Side:{-1,1}){
                float W=Side*(23+6*FMath::Cos(Phase*5));
                O(W,-12,16,Accent);T(0,5,W*1.41f,-3,W*.64f,-21,Accent);
                O(W*.62f,14,12,0x928BFA);O(W,-13,6,White);O(W*.67f,15,4,0xC9EDFF);
                T(0,0,Side*11,-23,Side*14,-23,White);
            }
            R(-3,-11,6,31,White);
        }else if(Id==4){
            R(-48,-39,96,78,0x2C8267);O(16,-15,16,0xFFF39E);
            for(int J=0;J<5;J++){
                float U=J*16-32,H=14+7*(J%3);
                T(U-16,H,U,-H,U+16,H,J%2?0x175154:0x8CC779);R(U-2,H,4,36-H,Navy);
            }
            R(-48,32,96,7,Navy);
        }else{
            O(0,-4,25,White);O(10,-12,22,Navy);
            for(int J=0;J<8;J++)O((J%2?1:-1)*(29+J%4*4),J*8-29,2+B,Accent);
            T(-48,39,-24,15,24,39,0x6566A7);T(-10,39,24,21,48,39,0x9996CC);
        }
    }
    static void Visitor(FDesk& D,float X,float Y,int J,float Cheer,float Bob){
        const uint32 Hair=J%3?0x192135:0x643A40,Face=J%4?0xFFD2A5:0xC97A54;
        const uint32 Jacket=GalleryColors[J%5+1];
        Y-=Cheer*(10.f+J%3*6.f)+Bob;
        D.Rect(X-11,Y+6,22,27,Jacket);
        for(int S:{-1,1}){
            D.Line(X+S*9,Y+11,X+S*17,Y+25-40*Cheer,Jacket,6);
            D.Disc(X+S*17,Y+25-40*Cheer,3.6f,Face);
        }
        D.Disc(X,Y-4,14,Hair);D.Disc(X,Y,11,Face);
        D.Rect(X-12,Y-10,17,5,Hair);
        D.Disc(X-4,Y,1.45f,Hair);D.Disc(X+4,Y,1.45f,Hair);
        if(Cheer>.2f)D.Disc(X,Y+5,2,0xD95A53);
    }
#include "Theater.inl"
#include "Garden.inl"
};
