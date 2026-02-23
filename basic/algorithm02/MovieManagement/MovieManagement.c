/*
    Movie Manager (Dynamic Array + TXT Save/Load)

    Features:
    1) Add movie
    2) List movies
    3) Search by title (substring)
    4) Update by ID
    5) Delete by ID
    6) Save to TXT (movies.txt)
    7) Load from TXT (movies.txt)

    Build:
      gcc movie_manager.c -o movie_manager
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE_LEN 64
#define GENRE_LEN 32
#define FILE_NAME "movies.txt"

typedef struct Movie
{
    int   id;
    char  title[TITLE_LEN];
    char  genre[GENRE_LEN];
    int   year;
    float rating; // 0.0 ~ 10.0
} Movie;

typedef struct MovieArray
{
    Movie* data;
    size_t size;
    size_t capacity;
    int nextId;
} MovieArray;

/* ----------------- 입력 유틸 ----------------- */

static void clear_stdin_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static void read_line(char* buf, size_t bufSize)
{
    if (!fgets(buf, (int)bufSize, stdin))
    {
        buf[0] = '\0';
        return;
    }

    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n')
        buf[n - 1] = '\0';
}

static int read_int(const char* prompt)
{
    int v;
    while (1)
    {
        printf("%s", prompt);
        if (scanf("%d", &v) == 1)
        {
            clear_stdin_line();
            return v;
        }
        printf("잘못된 입력입니다. 다시 입력하세요.\n");
        clear_stdin_line();
    }
}

static float read_float(const char* prompt)
{
    float v;
    while (1)
    {
        printf("%s", prompt);
        if (scanf("%f", &v) == 1)
        {
            clear_stdin_line();
            return v;
        }
        printf("잘못된 입력입니다. 다시 입력하세요.\n");
        clear_stdin_line();
    }
}

/* ----------------- 동적 배열 ----------------- */

static void movie_array_init(MovieArray* arr)
{
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
    arr->nextId = 1;
}

static void movie_array_free(MovieArray* arr)
{
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
    arr->nextId = 1;
}

static int movie_array_reserve(MovieArray* arr, size_t newCap)
{
    if (newCap <= arr->capacity) return 1;

    Movie* newData = (Movie*)realloc(arr->data, newCap * sizeof(Movie));
    if (!newData)
    {
        printf("메모리 할당 실패!\n");
        return 0;
    }

    arr->data = newData;
    arr->capacity = newCap;
    return 1;
}

static int movie_array_push(MovieArray* arr, const Movie* m)
{
    if (arr->size == arr->capacity)
    {
        size_t newCap = (arr->capacity == 0) ? 4 : (arr->capacity * 2);
        if (!movie_array_reserve(arr, newCap)) return 0;
    }

    arr->data[arr->size++] = *m;
    return 1;
}

static int movie_array_find_index_by_id(const MovieArray* arr, int id, size_t* outIdx)
{
    for (size_t i = 0; i < arr->size; ++i)
    {
        if (arr->data[i].id == id)
        {
            *outIdx = i;
            return 1;
        }
    }
    return 0;
}

static int movie_array_remove_at(MovieArray* arr, size_t idx)
{
    if (idx >= arr->size) return 0;

    for (size_t i = idx; i + 1 < arr->size; ++i)
        arr->data[i] = arr->data[i + 1];

    arr->size--;
    return 1;
}

/* ----------------- 출력 ----------------- */

static void print_movie_header(void)
{
    printf("------------------------------------------------------------\n");
    printf("%-5s | %-24s | %-10s | %-4s | %-6s\n", "ID", "Title", "Genre", "Year", "Rate");
    printf("------------------------------------------------------------\n");
}

static void print_movie_row(const Movie* m)
{
    printf("%-5d | %-24s | %-10s | %-4d | %-6.1f\n",
        m->id, m->title, m->genre, m->year, m->rating);
}

/* ----------------- 기능 ----------------- */

static void list_movies(const MovieArray* arr)
{
    if (arr->size == 0)
    {
        printf("등록된 영화가 없습니다.\n");
        return;
    }

    print_movie_header();
    for (size_t i = 0; i < arr->size; ++i)
        print_movie_row(&arr->data[i]);
    printf("------------------------------------------------------------\n");
    printf("총 %zu개\n", arr->size);
}

static void add_movie(MovieArray* arr)
{
    Movie m;
    m.id = arr->nextId++;

    printf("제목: ");
    read_line(m.title, TITLE_LEN);

    printf("장르: ");
    read_line(m.genre, GENRE_LEN);

    m.year = read_int("개봉년도: ");
    m.rating = read_float("평점(0.0~10.0): ");
    if (m.rating < 0.0f) m.rating = 0.0f;
    if (m.rating > 10.0f) m.rating = 10.0f;

    if (movie_array_push(arr, &m))
        printf("추가 완료! (ID=%d)\n", m.id);
}

static void search_by_title(const MovieArray* arr)
{
    char keyword[TITLE_LEN];
    printf("검색할 제목 키워드: ");
    read_line(keyword, sizeof(keyword));

    if (keyword[0] == '\0')
    {
        printf("키워드가 비어 있습니다.\n");
        return;
    }

    int found = 0;
    print_movie_header();
    for (size_t i = 0; i < arr->size; ++i)
    {
        if (strstr(arr->data[i].title, keyword) != NULL)
        {
            print_movie_row(&arr->data[i]);
            found = 1;
        }
    }
    printf("------------------------------------------------------------\n");
    if (!found) printf("검색 결과가 없습니다.\n");
}

static void update_movie(MovieArray* arr)
{
    int id = read_int("수정할 영화 ID: ");

    size_t idx;
    if (!movie_array_find_index_by_id(arr, id, &idx))
    {
        printf("해당 ID의 영화가 없습니다.\n");
        return;
    }

    Movie* m = &arr->data[idx];

    printf("현재 정보:\n");
    print_movie_header();
    print_movie_row(m);
    printf("------------------------------------------------------------\n");

    // 제목
    printf("새 제목(그대로 두려면 엔터): ");
    char buf[TITLE_LEN];
    read_line(buf, sizeof(buf));
    if (buf[0] != '\0')
    {
        strncpy(m->title, buf, TITLE_LEN);
        m->title[TITLE_LEN - 1] = '\0';
    }

    // 장르
    printf("새 장르(그대로 두려면 엔터): ");
    char gbuf[GENRE_LEN];
    read_line(gbuf, sizeof(gbuf));
    if (gbuf[0] != '\0')
    {
        strncpy(m->genre, gbuf, GENRE_LEN);
        m->genre[GENRE_LEN - 1] = '\0';
    }

    // 년도
    printf("새 개봉년도(그대로 두려면 -1): ");
    int year;
    if (scanf("%d", &year) == 1)
    {
        clear_stdin_line();
        if (year != -1) m->year = year;
    }
    else
    {
        clear_stdin_line();
        printf("년도 입력이 잘못되어 스킵합니다.\n");
    }

    // 평점
    printf("새 평점(그대로 두려면 -1): ");
    float rate;
    if (scanf("%f", &rate) == 1)
    {
        clear_stdin_line();
        if (rate != -1.0f)
        {
            if (rate < 0.0f) rate = 0.0f;
            if (rate > 10.0f) rate = 10.0f;
            m->rating = rate;
        }
    }
    else
    {
        clear_stdin_line();
        printf("평점 입력이 잘못되어 스킵합니다.\n");
    }

    printf("수정 완료!\n");
}

static void delete_movie(MovieArray* arr)
{
    int id = read_int("삭제할 영화 ID: ");

    size_t idx;
    if (!movie_array_find_index_by_id(arr, id, &idx))
    {
        printf("해당 ID의 영화가 없습니다.\n");
        return;
    }

    printf("정말 삭제할까요? (y/n): ");
    char ch = (char)getchar();
    clear_stdin_line();

    if (ch == 'y' || ch == 'Y')
    {
        movie_array_remove_at(arr, idx);
        printf("삭제 완료!\n");
    }
    else
    {
        printf("삭제 취소.\n");
    }
}

/* ----------------- TXT 저장/불러오기 -----------------
   포맷: id|title|genre|year|rating
   예: 1|Interstellar|SF|2014|9.5
------------------------------------------------------ */

static void save_to_file(const MovieArray* arr)
{
    FILE* fp = fopen(FILE_NAME, "w");
    if (!fp)
    {
        printf("파일 저장 실패: %s\n", FILE_NAME);
        return;
    }

    for (size_t i = 0; i < arr->size; ++i)
    {
        const Movie* m = &arr->data[i];
        fprintf(fp, "%d|%s|%s|%d|%.1f\n",
            m->id, m->title, m->genre, m->year, m->rating);
    }

    fclose(fp);
    printf("저장 완료: %s\n", FILE_NAME);
}

static void load_from_file(MovieArray* arr)
{
    FILE* fp = fopen(FILE_NAME, "r");
    if (!fp)
    {
        printf("불러올 파일이 없습니다: %s\n", FILE_NAME);
        return;
    }

    movie_array_free(arr);
    movie_array_init(arr);

    Movie m;
    int maxId = 0;

    // %63[^|] : '|' 전까지 최대 63글자 읽기
    // 마지막 \n은 "있을 수도 있고 없을 수도" 있으니, 라인 끝 처리 느낌으로 둠
    while (fscanf(fp, "%d|%63[^|]|%31[^|]|%d|%f",
        &m.id, m.title, m.genre, &m.year, &m.rating) == 5)
    {
        // 라인 끝 개행 제거(있으면)
        int c = fgetc(fp);
        if (c != '\n' && c != EOF) ungetc(c, fp);

        movie_array_push(arr, &m);
        if (m.id > maxId) maxId = m.id;
    }

    arr->nextId = maxId + 1;

    fclose(fp);
    printf("불러오기 완료: %s (총 %zu개)\n", FILE_NAME, arr->size);
}

/* ----------------- 메뉴 ----------------- */

static void print_menu(void)
{
    printf("\n=== 영화 관리 프로그램 (동적 배열 + TXT) ===\n");
    printf("1. 영화 추가\n");
    printf("2. 영화 목록\n");
    printf("3. 제목 검색\n");
    printf("4. 영화 수정(ID)\n");
    printf("5. 영화 삭제(ID)\n");
    printf("6. 파일 저장(movies.txt)\n");
    printf("7. 파일 불러오기(movies.txt)\n");
    printf("0. 종료\n");
}

int main(void)
{
    MovieArray arr;
    movie_array_init(&arr);

    // 시작 시 자동 로드(싫으면 주석 처리)
    load_from_file(&arr);

    while (1)
    {
        print_menu();
        int choice = read_int("선택: ");

        switch (choice)
        {
        case 1: add_movie(&arr); break;
        case 2: list_movies(&arr); break;
        case 3: search_by_title(&arr); break;
        case 4: update_movie(&arr); break;
        case 5: delete_movie(&arr); break;
        case 6: save_to_file(&arr); break;
        case 7: load_from_file(&arr); break;
        case 0:
            // 종료 시 자동 저장(싫으면 주석 처리)
            save_to_file(&arr);
            movie_array_free(&arr);
            printf("종료합니다.\n");
            return 0;
        default:
            printf("잘못된 선택입니다.\n");
            break;
        }
    }
}