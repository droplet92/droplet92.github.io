# pemn

홈페이지의 대문 영상을 제작한 Cocos2d-x 4.0 C++ 프로젝트입니다.
사이트는 `public/hello.mp4`를 사용합니다.

## 대문 영상 인코딩

새로 녹화하거나 편집한 영상을 `pemn/hello.mp4`에 둡니다. 이 입력 파일은 Git에서
제외됩니다. 기존 게시본은 1920×1080, 30fps, 11초짜리 Clipchamp 출력본에서
만들었습니다. 아래 명령은 입력 영상의 해상도와 프레임 속도를 유지합니다.

저장소 루트에서 PowerShell로 실행합니다. 먼저 임시 파일로 변환합니다.

```powershell
ffmpeg -n -i pemn/hello.mp4 -map_metadata -1 -c:v libx264 -preset medium -crf 23 -threads:v 6 -pix_fmt yuv420p -c:a libmp3lame -b:a 128k pemn/hello.web.mp4
```

결과를 재생해 확인한 뒤 다음 명령으로 게시본을 교체하고 `docs/`를 갱신합니다.

```powershell
Move-Item -LiteralPath pemn/hello.web.mp4 -Destination public/hello.mp4 -Force
npm run build
```

기존 입력 파일과 FFmpeg 4.3.1로 검증했을 때 영상과 음성 스트림은 게시본과
각각 바이트 단위로 일치했습니다. 게시본에는 빈 `Xtra` 메타데이터가 있어
파일 전체 크기는 8바이트 더 큽니다.

## Windows 빌드

Visual Studio 2022의 C++ 데스크톱 개발 도구와 CMake가 필요합니다.
저장소 루트에서 PowerShell로 실행합니다.

처음 클론했다면 Win32용 외부 라이브러리가 포함된 Cocos2d-x 4.0 배포본을 준비합니다.
아래 예시에서 배포본 경로를 설치 위치에 맞게 바꿉니다.
이미 `pemn/cocos2d`가 있으면 이 단계는 건너뜁니다.

```powershell
$engine = 'F:\Environment\cocos2d-x-4.0'
if (!(Test-Path -LiteralPath .\pemn\cocos2d)) {
    Copy-Item -LiteralPath $engine -Destination .\pemn\cocos2d -Recurse
}
```

엔진 폴더와 빌드 결과는 Git에서 제외됩니다. 저장소 위치가 바뀌면 기존
`win32-build` 폴더를 다른 곳에 옮긴 후 솔루션을 다시 생성합니다.

```powershell
cmake -S pemn -B pemn/win32-build -G "Visual Studio 17 2022" -A Win32 -T v143 "-DCMAKE_POLICY_VERSION_MINIMUM=3.5"
cmake --build pemn/win32-build --config Debug --target pemn --parallel 4
```

실행 파일은 `win32-build/bin/pemn/Debug/pemn.exe`에 생성됩니다.
