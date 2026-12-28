# ERBIL CITY: Driving Simulator

سەرەتای پڕۆژە (UE 5.5). ئەم کۆدە هێشتا compile و تاقی نەکراوەتەوە.

## پێویستییەکان
- Unreal Engine 5.5
- Visual Studio 2022 (C++ game development)
- Android Studio و SDK/NDK گونجاو لەگەڵ UE 5.5
- Git LFS

## هەنگاوەکان
1. کرتەی ڕاست لە `ErbilDriving.uproject` بکە، پاشان Generate Visual Studio project files.
2. پڕۆژەکە لە Visual Studio بیڵد بکە و بیکەرەوە.
3. لە Content Drawer: Add > Add Feature or Content Pack > Vehicle Template.
4. Blueprint Class دروست بکە لە `ErbilCar` بە ناوی `BP_ErbilCar`.
5. Skeletal Mesh و Anim Class ی ئۆتۆمبێلی Template دابنێ. ناوی ئێسقانی تایەکان بپشکنە (Phys_Wheel_FL ...).
6. ئاستێکی نوێ دروست بکە، `BP_ErbilCar` ی تێدا دابنێ و Auto Possess Player = Player 0.
7. Play: W/S، A/D، Space، C.
8. بۆ مۆبایل: Platforms > Android > Package Project.

## GitHub
```
git init
git lfs install
git add .
git commit -m "Initial project"
git branch -M main
git remote add origin <URL ی ڕیپۆکەت>
git push -u origin main
```

## هێشتا دروست نەکراوە
مینیوی سەرەکی، دوگمەی لەمسی بۆ کامێرا و handbrake، نەخشەی هەولێر، گەراج، ئەرکەکان، ئۆنلاین.
