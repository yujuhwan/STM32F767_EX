//AHB : 216MHz
//APB1 : 54MHz
//APB2 : 54Mhz

void Initialize_MCU(void) /* initialize STM32F767VGT6 MCU */
{
	// (1), (2) : 캐시를 사용하여 코드 실행 속도 향
    // (1) 명령 캐시 및 데이터 캐시 설정
    SCB_EnableICache(); // enable L1 instruction cache
    SCB_EnableDCache(); // enable L1 data cache

    // (2) ART 가속기, 프리페치 버퍼, 웨이트 사이클 설정 -> flash memory 설
    FLASH->ACR = 0x00000307; // 7 waits, enable ART accelerator and prefetch

    // (3)
    // HSE, HSI 모두 On, HSI 안정 확인, 임시로 HSI를 SYSCLK으로 사용, while문으로 SYSCLK 설정 완료 확인
    // HSE, HSI ON 유지 후 PLL 설정
    // HSE를 PLL입력으로 사용하여 216MHz를 만들어 SYSCLK으로 사용, PLL동작대
    // (3) HSE 및 PLL 설정(시스템 클록 SYSCLK = 216MHz)
    RCC->CR |= 0x00010001; // HSE on, HSI on
    while((RCC->CR & 0x00000002) == 0); // wait until HSIRDY = 1

    RCC->CFGR = 0x00000000; // SYSCLK = HSI
    while((RCC->CFGR & 0x0000000C) != 0); // wait until SYSCLK = HSI

    //PLL 설정
    RCC->CR = 0x00010001; // PLL off, HSE on, HSI on
    RCC->PLLCFGR = 0x09403608;  //1001 0100 0000 0011 0110 0000 1000
    							// HSE 16MHz를 8로 나눠서 2MHz를 만듬 --> PLL 내부의 VCO회로가 1~2MHz에서 안정적
    							// 2MHz에 216을 곱해서 432MHz --> 다시 2로 나눠서 216MHz 클럭을 생성
    							// SYSCLK = HSE*PLLN/PLLM/PLLP = 16MHz*216/8/2 = 216MHz
                                // PLL48CK = HSE*PLLN/PLLM/PLLQ = 16MHz*216/8/9 = 48MHz
    RCC->CR = 0x01010001; // PLL on, HSE on, HSI on
    while((RCC->CR & 0x02000000) == 0); // wait until PLLRDY = 1

    // (4) 216MHz 사용을 위해선 내부 LDO 전압을 높여서 사용해야 함, 대신 소비 전류가 증가함
    // (4) 오버드라이브 설정
    // 오버드라이브를 사용하지 않으면 STM32F767의 최대 속도는 180MHz
    // 216MHz를 위해서 오버드라이브 설정 --> MCU 내부 전압 레귤레이터 출력을 높임

    RCC->APB1ENR |= 0x10000000; // 전원모듈 클록(PWREN = 1)
    PWR->CR1 |= 0x00010000; // over-drive enable(ODEN = 1)
    while((PWR->CSR1 & 0x00010000) == 0); // ODRDY = 1 ?
    PWR->CR1 |= 0x00020000; // over-drive switching enable(ODSWEN = 1)
    while((PWR->CSR1 & 0x00020000) == 0); // ODSRDY = 1 ?
    //CPU 216MHz 설정 완료

    // 클록 최종 분주비 결정하여
    // SYSCLK, AHB = 216MHz
    // APB1/APB2 = 54MHz
    // (5) 주변장치 클록 설정(APB1CLK = APB2CLK = 54MHz)
    RCC->CFGR = 0x3040B402; // SYSCLK = PLL, AHB = 216MHz, APB1 = APB2 = 54MHz
    RCC->DCKCFGR1 = 0x01000000; // TIMxCLK = 216MHz
    while((RCC->CFGR & 0x0000000C) != 0x00000008); // wait until SYSCLK = PLL
    RCC->CR |= 0x00080000; // CSS on

    // (6) I/O 보상 설정 (50MHz 이상 쓸 때에는 권장)
    RCC->APB2ENR |= 0x00004000; // 주변장치 클록(SYSCFG = 1)
    SYSCFG->CMPCR = 0x00000001; // enable compensation cell
}
