#include <stddef.h>
#include <string.h>

#if defined(__clang__)
#pragma clang diagnostic ignored "-Wc23-extensions"
#endif

static const unsigned char blank[] = {
#embed "../../data/templates/blank.md" suffix(,)
    0
};

static const unsigned char blog_post[] = {
#embed "../../data/templates/blog-post.md" suffix(,)
    0
};

static const unsigned char journal_entry[] = {
#embed "../../data/templates/journal-entry.md" suffix(,)
    0
};

static const unsigned char lecture_notes[] = {
#embed "../../data/templates/lecture-notes.md" suffix(,)
    0
};

static const unsigned char letter[] = {
#embed "../../data/templates/letter.md" suffix(,)
    0
};

static const unsigned char meeting_notes[] = {
#embed "../../data/templates/meeting-notes.md" suffix(,)
    0
};

static const unsigned char project_brief[] = {
#embed "../../data/templates/project-brief.md" suffix(,)
    0
};

static const unsigned char readme[] = {
#embed "../../data/templates/readme.md" suffix(,)
    0
};

static const unsigned char recipe[] = {
#embed "../../data/templates/recipe.md" suffix(,)
    0
};

static const unsigned char report[] = {
#embed "../../data/templates/report.md" suffix(,)
    0
};

static const unsigned char resume[] = {
#embed "../../data/templates/resume.md" suffix(,)
    0
};

static const unsigned char weekly_planner[] = {
#embed "../../data/templates/weekly-planner.md" suffix(,)
    0
};

static const struct {
    const char *id;
    const unsigned char *body;
} templates[] = {
    { "blank", blank },
    { "blog-post", blog_post },
    { "journal-entry", journal_entry },
    { "lecture-notes", lecture_notes },
    { "letter", letter },
    { "meeting-notes", meeting_notes },
    { "project-brief", project_brief },
    { "readme", readme },
    { "recipe", recipe },
    { "report", report },
    { "resume", resume },
    { "weekly-planner", weekly_planner },
};

const char *write_template(int at)
{
    if (at < 0 || (size_t)at >= sizeof templates / sizeof *templates * 2)
        return "";
    return at % 2 ? (const char *)templates[at / 2].body : templates[at / 2].id;
}
