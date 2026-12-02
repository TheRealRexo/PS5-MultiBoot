#pragma once
#include <stdint.h>
#include <stddef.h>

/* Download directory on the PS5's internal storage (persistent across
 * reboots, unlike /tmp which is cleared). */
#define DL_DIR "/data/PS5-MultiBoot/downloads"
#define DL_VERSION "1.0.0"

enum { DL_IDLE = 0, DL_RUNNING, DL_DONE, DL_FAILED, DL_CANCELLED };

typedef struct {
  volatile int state;      /* IDLE / RUNNING / DONE / FAILED / CANCELLED */
  volatile int cancel;     /* set to 1 to pause/abort */
  char url[1024];          /* download URL */
  char path[1100];         /* final file path in DL_DIR */
  volatile uint64_t got, total, resumed_from;
  double t_start, t_done;
  int has_sidecar;
  char sha[65];            /* computed SHA-256 of downloaded file */
  char expect[65];         /* expected SHA-256 from sidecar or preset */
  char msg[400];           /* human-readable status */
} dl_job_t;

extern dl_job_t dl;

/* Start (or resume) a download.  Runs synchronously: blocks until done,
 * failed, or cancelled.  Callers that need progress should poll dl state. */
void dl_run(void);

/* Request cancellation of an in-progress download. */
void dl_cancel(void);

/* Free bytes available in DL_DIR (falls back to /data). */
uint64_t dl_free_bytes(void);

/* Extract a safe filename from a URL; returns 0 if the name ends in a
 * known image extension (.img, .iso, .img.xz, .iso.xz). */
int dl_name_from_url(const char *url, char *out, size_t ol);

/* Render a JSON progress object for the WebUI. */
void dl_json(char *out, size_t ol);
