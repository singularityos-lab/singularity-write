#include <stddef.h>
#include <string.h>

#if defined(__clang__)
#pragma clang diagnostic ignored "-Wc23-extensions"
#endif

static const char blank[] = {
#embed "../../data/templates/blank.md"
    , 0
};

static const char blog_post[] = {
#embed "../../data/templates/blog-post.md"
    , 0
};

static const char journal_entry[] = {
#embed "../../data/templates/journal-entry.md"
    , 0
};

static const char lecture_notes[] = {
#embed "../../data/templates/lecture-notes.md"
    , 0
};

static const char letter[] = {
#embed "../../data/templates/letter.md"
    , 0
};

static const char meeting_notes[] = {
#embed "../../data/templates/meeting-notes.md"
    , 0
};

static const char project_brief[] = {
#embed "../../data/templates/project-brief.md"
    , 0
};

static const char readme[] = {
#embed "../../data/templates/readme.md"
    , 0
};

static const char recipe[] = {
#embed "../../data/templates/recipe.md"
    , 0
};

static const char report[] = {
#embed "../../data/templates/report.md"
    , 0
};

static const char resume[] = {
#embed "../../data/templates/resume.md"
    , 0
};

static const char weekly_planner[] = {
#embed "../../data/templates/weekly-planner.md"
    , 0
};

static const struct {
    const char *id;
    const char *body;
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
    return at % 2 ? templates[at / 2].body : templates[at / 2].id;
}
