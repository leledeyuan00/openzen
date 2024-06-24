BITBUCKET_REPO_OWNER="lpresearch"
BITBUCKET_REPO_SLUG="openzen"
BITBUCKET_URL="https://api.bitbucket.org/2.0/repositories/$BITBUCKET_REPO_OWNER/$BITBUCKET_REPO_SLUG/downloads"

FILE_PATH=$(find . -path './OpenZen-*' -name '*.tar.gz' -print -quit)
echo "Uploading file: $FILE_PATH"

# Use curl to post the file
curl -X POST $BITBUCKET_URL -H "Authorization: Bearer $BITBUCKET_ACCESS_TOKEN" -F "files=@$FILE_PATH" --fail --show-error

echo "End of upload.sh"