// Complex Example 10: Event Pub-Sub System
// Covers closures, callbacks, map storage, dynamic list deletions, arrays, and event handlers.

class PubSub {
    constructor() {
        this.events = {};
    }

    // Subscribe to an event
    subscribe(event, callback) {
        if (!this.events[event]) {
            this.events[event] = [];
        }
        
        this.events[event].push(callback);
        console.log(`Subscribed to event: [${event}]`);

        // Return unsubscribe function
        return () => {
            this.events[event] = this.events[event].filter(cb => cb !== callback);
            console.log(`Unsubscribed from event: [${event}]`);
        };
    }

    // Publish/trigger an event
    publish(event, data) {
        if (!this.events[event]) return;
        
        console.log(`Publishing event: [${event}] with data:`, data);
        this.events[event].forEach(callback => callback(data));
    }
}

const broker = new PubSub();

// Add subscribers
const unsubscribeUserLogged = broker.subscribe("userLogin", (user) => {
    console.log(`[Handler A] Welcome email queued for: ${user.name}`);
});

const unsubscribeAnalytics = broker.subscribe("userLogin", (user) => {
    console.log(`[Handler B] Analytics logged: User ID ${user.id} logged in at ${new Date(user.timestamp)}`);
});

// Trigger login event
broker.publish("userLogin", { id: 42, name: "Naman", timestamp: 1700000000000 });

// Unsubscribe Handler A
unsubscribeUserLogged();

// Trigger login again - only Handler B should fire
broker.publish("userLogin", { id: 43, name: "Alice", timestamp: 1700000010000 });
