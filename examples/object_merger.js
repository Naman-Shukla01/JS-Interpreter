// Complex Example 9: Advanced Deep Merge and Cloning
// Covers rest parameters, spread operators, recursion, type checking, and deep merging objects.

function isObject(item) {
    return (item && typeof item === 'object' && !Array.isArray(item));
}

function deepMerge(target, ...sources) {
    if (!sources.length) return target;
    const source = sources.shift();

    if (isObject(target) && isObject(source)) {
        for (const key in source) {
            if (source.hasOwnProperty(key)) {
                if (isObject(source[key])) {
                    if (!target[key]) Object.assign(target, { [key]: {} });
                    deepMerge(target[key], source[key]);
                } else if (Array.isArray(source[key])) {
                    // Deep copy array
                    target[key] = [...source[key]];
                } else {
                    Object.assign(target, { [key]: source[key] });
                }
            }
        }
    }

    return deepMerge(target, ...sources);
}

// Complex nesting configurations to merge
const defaultConfig = {
    theme: "light",
    preferences: {
        notifications: true,
        sidebar: {
            visible: true,
            width: 250
        }
    },
    tags: ["system", "core"]
};

const userConfig = {
    theme: "dark",
    preferences: {
        sidebar: {
            width: 300
        }
    },
    tags: ["user", "custom"],
    version: "1.0.0"
};

console.log("Default Config:", defaultConfig);
console.log("User Config Override:", userConfig);

// Deep merge userConfig into a clone of defaultConfig
const finalConfig = deepMerge({}, defaultConfig, userConfig);
console.log("Merged Config:", finalConfig);

// Verify independence of the merged clone
finalConfig.preferences.sidebar.width = 400;
console.log("Modified Merged Sidebar Width:", finalConfig.preferences.sidebar.width);
console.log("Default Config Sidebar Width (should remain 250):", defaultConfig.preferences.sidebar.width);
