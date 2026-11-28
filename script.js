// Campus locations and simulated distances

const locations = [
    'Main Gate',
    'Cafeteria',
    'Central Library',
    'CSE Labs',
    'Admission Office',
    'Playground',
    'Auditorium'
];

const campusMap = [
    [0, 60, 140, 0, 0, 0, 0],
    [60, 0, 75, 180, 0, 0, 0],
    [140, 75, 0, 95, 110, 0, 0],
    [0, 180, 95, 0, 0, 120, 280],
    [0, 0, 110, 0, 0, 50, 0],
    [0, 0, 0, 120, 50, 0, 160],
    [0, 0, 0, 280, 0, 160, 0]
];

const n = locations.length;

const points = [
    [65, 65],
    [275, 45],
    [180, 165],
    [410, 145],
    [65, 275],
    [295, 310],
    [565, 280]
];

const byId = id => document.getElementById(id);


// Find the closest unvisited node

function closest(values, visited) {

    let node = -1;

    for (let i = 0; i < n; i++) {

        if (!visited[i] && values[i] < Infinity) {

            if (node === -1 || values[i] < values[node]) {
                node = i;
            }
        }
    }

    return node;
}


// Dijkstra's Algorithm

function dijkstra(source) {

    const distance = Array(n).fill(Infinity);
    const parent = Array(n).fill(-1);
    const visited = Array(n).fill(false);

    distance[source] = 0;

    for (let step = 0; step < n; step++) {

        const u = closest(distance, visited);

        if (u === -1) {
            break;
        }

        visited[u] = true;

        for (let v = 0; v < n; v++) {

            const weight = campusMap[u][v];

            if (
                !visited[v] &&
                weight > 0 &&
                distance[u] + weight < distance[v]
            ) {
                distance[v] = distance[u] + weight;
                parent[v] = u;
            }
        }
    }

    return { distance, parent };
}


// Prim's Algorithm

function prim() {

    const key = Array(n).fill(Infinity);
    const parent = Array(n).fill(-1);
    const visited = Array(n).fill(false);

    const edges = [];

    let total = 0;

    key[0] = 0;

    for (let step = 0; step < n; step++) {

        const u = closest(key, visited);

        if (u === -1) {
            break;
        }

        visited[u] = true;

        if (parent[u] !== -1) {

            edges.push([parent[u], u]);

            total += key[u];
        }

        for (let v = 0; v < n; v++) {

            const weight = campusMap[u][v];

            if (
                !visited[v] &&
                weight > 0 &&
                weight < key[v]
            ) {
                key[v] = weight;
                parent[v] = u;
            }
        }
    }

    return { edges, total };
}


// Quick Sort Algorithm

function quickSort(items, low, high) {

    if (low >= high) {
        return;
    }

    const pivot = items[high].distance;

    let i = low - 1;

    for (let j = low; j < high; j++) {

        if (items[j].distance <= pivot) {

            i++;

            [items[i], items[j]] = [items[j], items[i]];
        }
    }

    [items[i + 1], items[high]] =
        [items[high], items[i + 1]];

    quickSort(items, low, i);

    quickSort(items, i + 2, high);
}


// Create SVG elements for graph visualization

function svgElement(tag, attributes, text) {

    const element = document.createElementNS(
        'http://www.w3.org/2000/svg',
        tag
    );

    for (const key in attributes) {
        element.setAttribute(key, attributes[key]);
    }

    if (text !== undefined) {
        element.textContent = text;
    }

    return element;
}


// Display the campus graph

function drawGraph(edges = [], title = 'All connections') {

    const graph = byId('graph');

    graph.replaceChildren();

    byId('graphMode').textContent = title;

    for (let i = 0; i < n; i++) {

        for (let j = i + 1; j < n; j++) {

            if (!campusMap[i][j]) {
                continue;
            }

            const active = edges.some(([a, b]) =>
                (a === i && b === j) ||
                (a === j && b === i)
            );

            const [x1, y1] = points[i];
            const [x2, y2] = points[j];

            graph.append(
                svgElement('line', {
                    x1: x1,
                    y1: y1,
                    x2: x2,
                    y2: y2,
                    stroke: active ? '#237448' : '#b3c5bb',
                    'stroke-width': active ? 5 : 2
                })
            );

            const x = (x1 + x2) / 2;
            const y = (y1 + y2) / 2;

            graph.append(
                svgElement('rect', {
                    x: x - 18,
                    y: y - 10,
                    width: 36,
                    height: 20,
                    rx: 4,
                    fill: '#f7faf7'
                })
            );

            graph.append(
                svgElement('text', {
                    x: x,
                    y: y + 4,
                    'text-anchor': 'middle',
                    'font-size': 13,
                    fill: '#20342e'
                }, campusMap[i][j])
            );
        }
    }

    points.forEach(([x, y], i) => {

        graph.append(
            svgElement('circle', {
                cx: x,
                cy: y,
                r: 15,
                fill: '#123c32'
            })
        );

        graph.append(
            svgElement('text', {
                x: x,
                y: y + 5,
                'text-anchor': 'middle',
                'font-size': 13,
                fill: 'white'
            }, i)
        );

        graph.append(
            svgElement('text', {
                x: x,
                y: y + 31,
                'text-anchor': 'middle',
                'font-size': 13,
                'font-weight': 'bold',
                fill: '#20342e'
            }, locations[i])
        );
    });
}


// Create result tables

function makeTable(headers, rows) {

    return '<div class="table-wrap"><table><thead><tr>' +

        headers.map(header =>
            '<th>' + header + '</th>'
        ).join('') +

        '</tr></thead><tbody>' +

        rows.map(row =>
            '<tr>' +
            row.map(cell =>
                '<td>' + cell + '</td>'
            ).join('') +
            '</tr>'
        ).join('') +

        '</tbody></table></div>';
}


// Format distance values

function distanceText(value) {

    if (Number.isFinite(value)) {
        return value + ' m';
    }

    return 'Unreachable';
}


// Add campus locations to dropdown menus

for (const id of ['source', 'destination']) {

    locations.forEach((name, i) => {

        byId(id).add(new Option(name, i));

    });
}

byId('destination').value = '6';


// Find shortest path button

byId('find').onclick = function () {

    const source = Number(byId('source').value);

    const destination = Number(
        byId('destination').value
    );

    const result = dijkstra(source);

    if (!Number.isFinite(result.distance[destination])) {

        byId('route').textContent = 'No path found.';

        drawGraph();

        return;
    }

    const path = [];

    for (
        let node = destination;
        node !== -1;
        node = result.parent[node]
    ) {
        path.unshift(node);
    }

    const edges = path.slice(1).map(
        (node, i) => [path[i], node]
    );

    byId('route').innerHTML =

        '<strong>Total distance: ' +

        distanceText(result.distance[destination]) +

        '</strong><p>' +

        path.map(i => locations[i]).join(' → ') +

        '</p>';

    drawGraph(edges, 'Shortest path');
};


// Display all shortest distances

byId('all').onclick = function () {

    const source = Number(byId('source').value);

    const result = dijkstra(source);

    byId('route').innerHTML = makeTable(

        ['Location', 'Distance'],

        locations.map((name, i) => [
            name,
            distanceText(result.distance[i])
        ])
    );

    drawGraph();
};


// Minimum cable network button

byId('network').onclick = function () {

    const result = prim();

    if (result.edges.length !== n - 1) {

        byId('networkResult').textContent =
            'No spanning tree exists.';

        return;
    }

    byId('networkResult').innerHTML =

        '<strong>Total cable: ' +

        result.total +

        ' m</strong>' +

        makeTable(

            ['From', 'To', 'Length'],

            result.edges.map(([a, b]) => [
                locations[a],
                locations[b],
                campusMap[a][b] + ' m'
            ])
        );

    drawGraph(
        result.edges,
        'Minimum spanning tree'
    );
};


// Sort campus locations by distance

byId('sort').onclick = function () {

    const result = dijkstra(0);

    const items = [];

    for (let i = n - 1; i > 0; i--) {

        items.push({
            name: locations[i],
            distance: result.distance[i]
        });
    }

    quickSort(items, 0, items.length - 1);

    byId('sortResult').innerHTML = makeTable(

        ['Rank', 'Location', 'Distance'],

        items.map((item, i) => [
            i + 1,
            item.name,
            distanceText(item.distance)
        ])
    );
};


// Reset graph visualization

byId('reset').onclick = function () {

    drawGraph();
};


// Display adjacency matrix

byId('matrix').innerHTML = makeTable(

    ['Location', ...locations],

    campusMap.map((row, i) => [
        locations[i],
        ...row
    ])
);


// Display graph when the website loads

drawGraph();
