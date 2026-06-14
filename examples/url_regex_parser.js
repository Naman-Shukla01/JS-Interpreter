// Complex Example 4: URL Regex Parser
// Covers advanced string operations, Regex matching, substring extraction, splitting, and object mapping.

function parseUrl(url) {
    // Regex for parsing URL: protocol://host:port/path?query#hash
    const urlPattern = /^([^:/?#]+):\/\/([^/?#]+)([^?#]*)(\?[^#]*)?(#.*)?/;
    const match = url.match(urlPattern);

    if (!match) {
        throw new Error("Invalid URL format");
    }

    const [, protocol, authority, path, query, hash] = match;
    
    // Parse host and port from authority
    let host = authority;
    let port = "";
    const portIndex = authority.indexOf(":");
    if (portIndex !== -1) {
        host = authority.substring(0, portIndex);
        port = authority.substring(portIndex + 1);
    }

    // Parse query string into key-value pairs
    const queryParams = {};
    if (query) {
        const cleanQuery = query.startsWith("?") ? query.substring(1) : query;
        const pairs = cleanQuery.split("&");
        for (const pair of pairs) {
            const index = pair.indexOf("=");
            if (index !== -1) {
                const key = pair.substring(0, index);
                const value = pair.substring(index + 1);
                queryParams[decodeURIComponent(key)] = decodeURIComponent(value);
            } else {
                queryParams[decodeURIComponent(pair)] = true;
            }
        }
    }

    return {
        protocol,
        host,
        port: port ? parseInt(port, 10) : null,
        path: path || "/",
        queryParams,
        hash: hash || ""
    };
}

// Simple decodeURIComponent shim (since QuickJS doesn't implement web APIs like decodeURIComponent in core JS, we can use built-in, or implement a basic fallback)
function decodeURIComponent(str) {
    return str.replace(/%20/g, " ").replace(/%2F/g, "/"); // simple fallback
}

const sampleUrl = "https://subdomain.example.com:8080/path/to/resource?user=John%20Doe&id=1234&active#section-1";
console.log("Parsing URL:", sampleUrl);
const parsed = parseUrl(sampleUrl);
console.log("Parsed URL Object:", parsed);
console.log("Query parameters: name =", parsed.queryParams.user, ", id =", parsed.queryParams.id);
