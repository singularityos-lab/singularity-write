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

static const unsigned char blog_post_it[] = {
#embed "../../data/templates/it/blog-post.md" suffix(,)
    0
};

static const unsigned char journal_entry_it[] = {
#embed "../../data/templates/it/journal-entry.md" suffix(,)
    0
};

static const unsigned char lecture_notes_it[] = {
#embed "../../data/templates/it/lecture-notes.md" suffix(,)
    0
};

static const unsigned char letter_it[] = {
#embed "../../data/templates/it/letter.md" suffix(,)
    0
};

static const unsigned char meeting_notes_it[] = {
#embed "../../data/templates/it/meeting-notes.md" suffix(,)
    0
};

static const unsigned char project_brief_it[] = {
#embed "../../data/templates/it/project-brief.md" suffix(,)
    0
};

static const unsigned char readme_it[] = {
#embed "../../data/templates/it/readme.md" suffix(,)
    0
};

static const unsigned char recipe_it[] = {
#embed "../../data/templates/it/recipe.md" suffix(,)
    0
};

static const unsigned char report_it[] = {
#embed "../../data/templates/it/report.md" suffix(,)
    0
};

static const unsigned char resume_it[] = {
#embed "../../data/templates/it/resume.md" suffix(,)
    0
};

static const unsigned char weekly_planner_it[] = {
#embed "../../data/templates/it/weekly-planner.md" suffix(,)
    0
};

static const unsigned char blog_post_es[] = {
#embed "../../data/templates/es/blog-post.md" suffix(,)
    0
};

static const unsigned char journal_entry_es[] = {
#embed "../../data/templates/es/journal-entry.md" suffix(,)
    0
};

static const unsigned char lecture_notes_es[] = {
#embed "../../data/templates/es/lecture-notes.md" suffix(,)
    0
};

static const unsigned char letter_es[] = {
#embed "../../data/templates/es/letter.md" suffix(,)
    0
};

static const unsigned char meeting_notes_es[] = {
#embed "../../data/templates/es/meeting-notes.md" suffix(,)
    0
};

static const unsigned char project_brief_es[] = {
#embed "../../data/templates/es/project-brief.md" suffix(,)
    0
};

static const unsigned char readme_es[] = {
#embed "../../data/templates/es/readme.md" suffix(,)
    0
};

static const unsigned char recipe_es[] = {
#embed "../../data/templates/es/recipe.md" suffix(,)
    0
};

static const unsigned char report_es[] = {
#embed "../../data/templates/es/report.md" suffix(,)
    0
};

static const unsigned char resume_es[] = {
#embed "../../data/templates/es/resume.md" suffix(,)
    0
};

static const unsigned char weekly_planner_es[] = {
#embed "../../data/templates/es/weekly-planner.md" suffix(,)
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
    { "it/blog-post", blog_post_it },
    { "it/journal-entry", journal_entry_it },
    { "it/lecture-notes", lecture_notes_it },
    { "it/letter", letter_it },
    { "it/meeting-notes", meeting_notes_it },
    { "it/project-brief", project_brief_it },
    { "it/readme", readme_it },
    { "it/recipe", recipe_it },
    { "it/report", report_it },
    { "it/resume", resume_it },
    { "it/weekly-planner", weekly_planner_it },
    { "es/blog-post", blog_post_es },
    { "es/journal-entry", journal_entry_es },
    { "es/lecture-notes", lecture_notes_es },
    { "es/letter", letter_es },
    { "es/meeting-notes", meeting_notes_es },
    { "es/project-brief", project_brief_es },
    { "es/readme", readme_es },
    { "es/recipe", recipe_es },
    { "es/report", report_es },
    { "es/resume", resume_es },
    { "es/weekly-planner", weekly_planner_es },
};

const char *write_template(int at)
{
    if (at < 0 || (size_t)at >= sizeof templates / sizeof *templates * 2)
        return "";
    return at % 2 ? (const char *)templates[at / 2].body : templates[at / 2].id;
}
