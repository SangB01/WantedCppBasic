#pragma once

//int variable = 0; // 일방적으로 이렇게 선언하면 글로벌 변수가 된다
                  // 다른 FIle 1, 2에서 인클루드하면 꼬임
                  // 방지하려면 static 써야함

static int variable = 0;
