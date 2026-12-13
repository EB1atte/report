#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "sqlite3.h"

int main()
{
    sqlite3* db;
    sqlite3_stmt* stmt;
    char name[50];

    // 데이터베이스 생성
    sqlite3_open(":memory:", &db);

    // 성적 테이블 생성
    sqlite3_exec(db,
        "CREATE TABLE student(name TEXT, c INT, english INT);",
        NULL, NULL, NULL);

    // 학생 4명의 성적 저장
    sqlite3_exec(db,
        "INSERT INTO student VALUES('Kim', 90, 80);"
        "INSERT INTO student VALUES('Lee', 85, 95);"
        "INSERT INTO student VALUES('Park', 70, 85);"
        "INSERT INTO student VALUES('Choi', 95, 90);",
        NULL, NULL, NULL);

    // 검색할 이름 입력
    printf("이름 입력: ");
    scanf("%49s", name);

    // 이름으로 학생 검색
    sqlite3_prepare_v2(db,
        "SELECT * FROM student WHERE name = ?;",
        -1, &stmt, NULL);

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_TRANSIENT);

    // 검색 결과 출력
    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        printf("이름: %s\n", sqlite3_column_text(stmt, 0));
        printf("C언어: %d\n", sqlite3_column_int(stmt, 1));
        printf("영어: %d\n", sqlite3_column_int(stmt, 2));
    }
    else
    {
        printf("학생을 찾을 수 없습니다.\n");
    }

    // 데이터베이스 종료
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}