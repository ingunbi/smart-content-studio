"""Two maintenance tickets for the book's data-driven UE 5.9 workshop."""


def node(title, body, visual, *actions, auto=None):
    item = {"title": title, "body": body, "visual": visual + ".png", "actions": list(actions)}
    if auto:
        item["auto"] = auto
    return item


NODES = {
    "dispatch": node("운반 로봇 정비소", "동측 장전대 E에서 서측 접수대 W로 시료를 운반한다. 두 일감 모두 출발하지 않는 R7로 시작한다. 시험 중에는 시료를 선반에 두고, 빈 차가 양쪽 도킹선을 통과한 뒤 적재한다.", "dispatch",
                     ("청색 시료 17", "a_start"), ("황색 시료 24", "b_start"), ("프로젝트 선택", "@home")),
    "a_start": node("17번 시료 · 출발 대기", "봉인된 청색 시료는 아직 E 선반에 있다. R7의 운행 요청등은 한 번 켜졌지만 바퀴와 위치 표식은 그대로다. 대기 원인을 좁힐 검사를 고른다.", "a_start",
                    ("점검선에서 구동 시험", "a_drive"), ("전방 감지구역 확인", "a_clear"), ("운행 다시 요청", "a_repeat")),
    "a_repeat": node("같은 요청, 같은 자리", "출발 요청을 한 번 더 보냈다. R7은 E 도킹선에 있고, 접수대에는 도착 기록이 없다. 반복 입력은 원인을 구분할 측정값을 주지 못했다.", "a_start",
                     ("구동 시험", "a_drive"), ("감지구역 확인", "a_clear")),
    "a_drive": node("국소 왕복 · 20cm", "점검 모드에서 R7이 표시선을 따라 20cm 전진한 뒤 E 기준선으로 돌아왔다. 바퀴 표식과 차체 표식이 함께 움직였고 시료는 선반에 있다. 이제 출발 구역이 비었는지 확인한다.", "a_drive",
                    ("감지구역 확인", "a_both"), ("모터 교체 시도", "a_motor")),
    "a_motor": node("모터 교체 보류", "정비표에 방금 확인한 왕복 이동 기록이 있다. 모터 교체 근거가 없어 교체를 보류했고 새 부품은 소모되지 않았다. 통로와 작업표를 이어서 살핀다.", "a_drive",
                    ("감지구역 확인", "a_both")),
    "a_clear": node("전방 구역 · 비어 있음", "출발 감지구역에는 물체가 없고 전방 입력도 OFF다. 여기서 아는 것은 출발 지점 주변의 상태뿐이다. 바퀴와 차체가 함께 움직이는지 점검선에서 확인한다.", "a_clear",
                    ("구동 왕복 시험", "a_both"), ("운행 다시 요청", "a_clear_retry")),
    "a_clear_retry": node("출발 재요청 · 감지 OFF 유지", "출발 신호를 한 번 더 주었지만 R7은 E에 그대로 있다. 출발 구역이 비었다는 관찰은 유지된다. 아직 확인하지 않은 구동 왕복을 시험한다.", "a_clear",
                          ("구동 왕복 시험", "a_both")),
    "a_both": node("두 측정값 대조", "점검 왕복 20cm가 성립했고, 출발 감지구역은 비어 있다. 정상 운행을 시작하려면 이 일감에 도착지가 지정돼 있어야 한다. 장전대의 작업표와 시료 꼬리표를 맞춰 본다.", "a_both",
                   ("작업표와 꼬리표 대조", "a_manifest")),
    "a_manifest": node("작업표의 빈칸", "17번 시료 꼬리표에는 ‘서측 W’가 찍혀 있다. 작업표에는 출발지 E와 시료 번호만 있고 복귀 목적지 칸이 비어 있다. 꼬리표와 일치하는 목적지를 기입한다.", "a_manifest",
                       ("서측 W 지정", "a_fixed"), ("동측 E 지정", "a_wrong")),
    "a_wrong": node("자기 도킹선 지정 거절", "E는 현재 차가 서 있는 장전대다. 이 표를 승인하면 17번 시료가 같은 자리를 목적지로 삼으므로 검표기가 수정을 거절했다. 아직 목적지는 비어 있다.", "a_wrong",
                    ("꼬리표 다시 읽기", "a_manifest")),
    "a_fixed": node("복귀표 E → W 기록", "시료 17의 반환 목적지를 서측 W로 기록했다. 지금 바뀐 것은 출발 허가의 한 조건이다. 시료는 선반에 두고 빈 차를 보내 도킹과 귀환을 확인한다.", "a_fixed",
                    ("빈 차 출발", "a_test_mid"), ("먼저 시료 적재", "a_load_denied")),
    "a_load_denied": node("빈 차 검증 대기", "적재함은 비어 있고 17번 봉인은 선반에 있다. W 도킹과 E 귀환이 아직 확인되지 않아 적재를 보류했다. 같은 조건에서 빈 차를 먼저 보낸다.", "a_fixed",
                          ("빈 차 출발", "a_test_mid")),
    "a_test_mid": node("빈 차 · 중앙 표식 통과", "R7이 동측 출발선을 떠나 중앙 기준선 M을 지났다. 적재함은 비어 있다. 다음 장면에서 서측 도킹선과 정지 위치를 확인한다.", "a_test_mid",
                       ("도착 장면 보기", "a_test_w"), auto=(1.8, "a_test_w")),
    "a_test_w": node("빈 차 · W 도킹", "차체 기준선이 W의 흰색 도킹선과 맞는다. 접수함은 비어 있고 시료는 여전히 E에 있다. 점검 운행의 마지막 단계로 빈 차를 E에 돌려보낸다.", "a_test_w",
                     ("빈 차 E로 귀환", "a_ready")),
    "a_ready": node("E 복귀 · 적재 가능", "R7이 E 도킹선에 돌아왔다. E → M → W → E의 빈 차 기록이 닫혔다. 선반의 17번 시료를 차체에 옮긴다.", "a_ready",
                    ("17번 시료 적재", "a_loaded")),
    "a_loaded": node("시료 17 · 차체에 고정", "E 선반이 비고 청색 시료가 R7 적재함에 하나 있다. 작업표의 목적지는 W다. 실제 운반을 요청한다.", "a_loaded",
                     ("서측 접수대로 운반", "a_carry")),
    "a_carry": node("17번 운반 · M 통과", "청색 시료와 R7이 함께 중앙 표식을 지났다. W 접수함은 아직 비어 있다. 도착한 뒤에만 인계를 시도할 수 있다.", "a_carry",
                    ("도착 장면 보기", "a_at_w"), auto=(1.8, "a_at_w")),
    "a_at_w": node("W 도착 · 인계 대기", "R7이 W 도킹선에 섰고 시료 17은 차체에 남아 있다. 수령표의 번호를 맞춰 시료를 접수함으로 옮기고 서명한다.", "a_at_w",
                   ("17번 대조 후 인계", "a_done")),
    "a_done": node("시료 17 접수 완료", "청색 시료는 W 접수함에 있고 차체는 비었다. 수령표에 17과 접수 1건이 남았다. 다른 일감을 열면 그 일감의 초기 배치에서 시작한다.", "a_done",
                   ("황색 시료 24 열기", "b_start"), ("정비소 일감 목록", "dispatch"), ("프로젝트 선택", "@home")),
    "b_start": node("24번 시료 · 출발 대기", "황색 시료는 E 선반에 있고 R7은 같은 도킹선에서 멈췄다. 이번에도 정지 화면 하나로는 원인을 정할 수 없다. 목적지와 전방 정지 입력을 따로 점검한다.", "b_start",
                    ("작업표 검사", "b_ticket"), ("전방 입력 검사", "b_sensor")),
    "b_ticket": node("24번 작업표 · 목적지 W", "시료 24의 작업표와 꼬리표가 모두 서측 W를 가리킨다. 출발지와 목적지가 동일한지도 확인했다. 변경할 칸이 없으므로 정지 입력을 확인한다.", "b_ticket",
                     ("전방 정지 입력 읽기", "b_compare"), ("복귀표 덮어쓰기", "b_overwrite")),
    "b_overwrite": node("같은 목적지 재기입 보류", "기존 목적지와 새로 쓰려는 목적지가 모두 W다. 작업표는 바뀌지 않았고 전방 정지 입력도 해제되지 않았다. 이번에는 감지구역에서 근거를 찾는다.", "b_ticket",
                        ("전방 입력 읽기", "b_compare")),
    "b_sensor": node("감지 입력 · ON", "계기에는 전방 물체까지 55cm, 정지 입력 ON이 표시된다. 센서 표시만으로 물체의 정체나 센서 고장을 확정할 수는 없다. 먼저 작업표가 유효한지 대조한다.", "b_sensor",
                     ("작업표 대조", "b_compare")),
    "b_compare": node("작업표 정상 · 감지 ON", "복귀 목적지는 W이고 정지 입력은 ON이다. 현장 눈금에서 측정한 앞쪽 물체의 위치와 계기 값을 비교한다. 센서 입력을 우회하는 명령은 제공하지 않는다.", "b_compare",
                      ("출발 구역 확대", "b_object"), ("경보만 확인 처리", "b_ack")),
    "b_ack": node("경보 확인 · 점유 유지", "경보 확인 표시는 접수됐지만 빈 운반함은 제자리에 있고 전방 입력은 여전히 ON이다. 차체는 출발하지 않았다. 구역 안 물체와 표시를 맞춰 본다.", "b_ack",
                  ("출발 구역 확대", "b_object")),
    "b_object": node("빈 운반함이 정지구역 점유", "E 앞의 큰 회색 물체는 시료가 아니라 회수용 빈 운반함이다. 앞면이 55cm 눈금에 있고, 정지구역의 경계는 80cm다. 통로 밖 점선 보관칸으로 운반함을 옮긴다.", "b_object",
                     ("빈 함을 보관칸으로", "b_cleared"), ("경보 확인만 하기", "b_ack")),
    "b_cleared": node("통로 회복 · 입력 OFF", "회색 운반함이 보관칸에 들어갔고 전방 구역이 비면서 정지 입력이 OFF로 바뀌었다. 감지가 계속 살아 있는지 시험판을 같은 구역에 한 번 넣었다가 뺀다.", "b_cleared",
                      ("시험판 넣기", "b_plate"), ("바로 적재 요청", "b_skip")),
    "b_skip": node("정지 입력 재시험 대기", "입력 OFF 한 번만으로는 구역이 다시 막혔을 때 멈출지 알 수 없다. 황색 시료는 선반에 두고, 빈 차를 세운 상태로 감지 변화를 먼저 읽는다.", "b_cleared",
                   ("시험판 넣기", "b_plate")),
    "b_plate": node("시험판 진입 · ON", "점검용 흰 판을 40cm 눈금에 놓자 정지 입력이 다시 ON이 됐다. R7은 E에 정지해 있다. 판을 뺀 뒤 입력이 되돌아오는지 확인한다.", "b_plate",
                    ("시험판 빼기", "b_rearmed")),
    "b_rearmed": node("시험판 제거 · OFF", "시험판을 치워 입력이 OFF로 돌아왔다. 55cm 운반함 점유와 제거, 40cm 시험판의 진입과 제거가 각각 표시와 맞았다. 빈 차를 보내 실제 통로를 확인한다.", "b_rearmed",
                      ("빈 차 출발", "b_test_mid")),
    "b_test_mid": node("빈 차 · 중앙 표식 통과", "빈 차가 보관칸 옆을 지나 중앙 M에 닿았다. 운반함은 통로 밖에 남아 있다. 서측 끝의 도킹선을 확인한다.", "b_test_mid",
                       ("도착 장면 보기", "b_test_w"), auto=(1.8, "b_test_w")),
    "b_test_w": node("빈 차 · W 도킹", "빈 R7이 W에 정지했다. 시험판과 빈 운반함이 통로로 돌아오지 않았고 접수 기록도 생기지 않았다. 빈 차를 E에 돌려보내 황색 시료를 준비한다.", "b_test_w",
                     ("빈 차 E로 귀환", "b_ready")),
    "b_ready": node("E 복귀 · 적재 가능", "빈 차가 E 도킹선으로 돌아왔다. 24번 황색 시료는 선반에 하나, W 접수함은 비어 있다. 번호를 맞춰 적재한다.", "b_ready",
                    ("24번 시료 적재", "b_loaded")),
    "b_loaded": node("시료 24 · 차체에 고정", "E 선반에서 꺼낸 황색 시료가 R7 적재함에 있다. 서측 W 작업표와 빈 통로를 확인했다. 실제 운반을 요청한다.", "b_loaded",
                     ("서측 접수대로 운반", "b_carry")),
    "b_carry": node("24번 운반 · M 통과", "차체의 황색 시료가 중앙 기준선을 지났다. 시료 봉인의 번호는 24 그대로다. 도착 후 수령표와 대조한다.", "b_carry",
                    ("도착 장면 보기", "b_at_w"), auto=(1.8, "b_at_w")),
    "b_at_w": node("W 도착 · 인계 대기", "R7은 W에 섰지만 황색 시료는 아직 차에 있고 접수함은 비어 있다. 일감의 마지막 행동은 운반 완료 보고에 필요한 수령이다.", "b_at_w",
                   ("24번 대조 후 인계", "b_done")),
    "b_done": node("시료 24 접수 완료", "W 접수함의 황색 시료, 빈 차체, 번호 24 수령표가 같은 인계를 가리킨다. 점유가 풀린 뒤에도 센서가 ON과 OFF로 다시 바뀌는 것을 확인하고 마친 일감이다.", "b_done",
                   ("청색 시료 17 열기", "a_start"), ("정비소 일감 목록", "dispatch"), ("프로젝트 선택", "@home")),
}

PROJECT = {
    "id":"robot", "title":"운반 로봇 정비소",
    "brief":"정지한 운반차의 원인을 판별하고 빈 차 재시험을 거쳐 시료를 인계한다.",
    "start":"dispatch", "nodes":NODES,
}


def route(first, steps):
    """Record expected transitions independently from the button data."""
    result=[]
    for button, expected in steps:
        result.append((first,button,expected))
        first=expected
    return result


WALKTHROUGHS = [
    route("dispatch",[(1,"a_start"),(3,"a_repeat"),(1,"a_drive"),(2,"a_motor"),(1,"a_both"),
          (1,"a_manifest"),(2,"a_wrong"),(1,"a_manifest"),(1,"a_fixed"),(2,"a_load_denied"),
          (1,"a_test_mid"),(1,"a_test_w"),(1,"a_ready"),(1,"a_loaded"),(1,"a_carry"),(1,"a_at_w"),(1,"a_done")]),
    route("dispatch",[(2,"b_start"),(1,"b_ticket"),(2,"b_overwrite"),(1,"b_compare"),(2,"b_ack"),
          (1,"b_object"),(1,"b_cleared"),(2,"b_skip"),(1,"b_plate"),(1,"b_rearmed"),
          (1,"b_test_mid"),(1,"b_test_w"),(1,"b_ready"),(1,"b_loaded"),(1,"b_carry"),(1,"b_at_w"),(1,"b_done")]),
    route("dispatch",[(1,"a_start"),(2,"a_clear"),(2,"a_clear_retry"),(1,"a_both"),(1,"a_manifest"),(1,"a_fixed"),
          (1,"a_test_mid"),(1,"a_test_w"),(1,"a_ready"),(1,"a_loaded"),(1,"a_carry"),(1,"a_at_w"),(1,"a_done")]),
    route("dispatch",[(2,"b_start"),(2,"b_sensor"),(1,"b_compare"),(1,"b_object"),(1,"b_cleared"),
          (1,"b_plate"),(1,"b_rearmed"),(1,"b_test_mid"),(1,"b_test_w"),(1,"b_ready"),(1,"b_loaded"),
          (1,"b_carry"),(1,"b_at_w"),(1,"b_done")]),
]
