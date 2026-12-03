import os
import re
import sys
from urllib.parse import urlsplit

import requests

REQUEST_TIMEOUT_S = 30


def call_github_api(url, headers):
    try:
        r = requests.get(url, headers=headers, timeout=REQUEST_TIMEOUT_S)
    except requests.exceptions.RequestException as e:
        print(f"Error: GitHub API request failed: {e}", file=sys.stderr)
        sys.exit(1)

    if r.status_code != 200:
        print(
            f"Error: GitHub API returned HTTP {r.status_code} for {url}",
            file=sys.stderr,
        )
        sys.exit(1)
    return r


def _version_sort_key(version):
    """Natural version key compatible with distutils LooseVersion."""
    parts = re.split(r'(\d+)', version)
    return [(0, int(p)) if p.isdigit() else (1, p) for p in parts if p]


def get_github_tags(branch):

    GITHUB_URL = 'https://api.github.com'

    tags = []

    headers = {
        'Accept': 'application/vnd.github+json',
    }
    github_token = os.environ.get('GITHUB_TOKEN')
    if github_token:
        headers['Authorization'] = f'token {github_token}'

    tag_url = f'{GITHUB_URL}/repos/brave/brave-core/tags?page=1&per_page=100'
    branch_re = re.compile(re.escape(branch))

    r = call_github_api(tag_url, headers=headers)
    next_request = ""

    # The GitHub API returns paginated results of 100 items maximum per
    # response. We will loop until there is no next link header returned
    # in the response header. This is documented here:
    # https://developer.github.com/v3/#pagination
    while next_request is not None:
        for item in r.json():
            if branch_re.search(item['name']):
                tags.append(item['name'])
        if r.links.get("next"):
            next_request = r.links["next"]["url"]
            # The Link header is server-controlled; never forward the
            # Authorization header to a different host or scheme.
            parsed = urlsplit(next_request)
            if parsed.scheme != 'https' or parsed.netloc != 'api.github.com':
                print(
                    f"Error: Refusing pagination URL outside "
                    f"api.github.com: {next_request}",
                    file=sys.stderr,
                )
                sys.exit(1)
            r = call_github_api(next_request, headers=headers)
        else:
            next_request = None

    return tags


def main():
    branch = os.environ.get('CHANNEL_BRANCH')
    if not branch:
        print(
            "Error: CHANNEL_BRANCH environment variable is not set",
            file=sys.stderr,
        )
        sys.exit(1)
    match = re.search(r'\d+[.]\d+', branch)
    if match:
        branch = match.group(0)
    else:
        print(f"Error: Malformed branch '{branch}'", file=sys.stderr)
        sys.exit(1)

    items = get_github_tags(branch)
    if not items:
        print(f"Error: No GitHub tags matched branch '{branch}'", file=sys.stderr)
        sys.exit(1)

    sorted_list = sorted(items, key=_version_sort_key, reverse=True)
    print(sorted_list[0])


if __name__ == '__main__':
    sys.exit(main())
