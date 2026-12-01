CRUX_CHROME_VERSION = _Info('cruxChromeVersion', 'GenericSet', str)
CRUX_TAG = _Info('cruxTag', 'GenericSet', str)
CRUX_VARIATIONS_REVISIONS = _Info(
    'cruxVariationsRevisions', 'GenericSet', str
)
CRUX_JOB_NAME = _Info('cruxJobName', 'GenericSet', str)
CRUX_JOB_ID = _Info('cruxJobId', 'GenericSet', str)
CRUX_TRACE_PATH = _Info('cruxTracePath', 'GenericSet', str)

# Rewrite _CACHED_INFO_TYPES
_CACHED_INFO_TYPES = _CreateCachedInfoTypes()
