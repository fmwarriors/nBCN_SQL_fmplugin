# GIS / Spatial Features for nBCN_SQL

This document outlines the planned GIS (Geographic Information System) and spatial features for the nBCN_SQL FileMaker plugin.

---

## Overview

FileMaker has zero native GIS support. Adding spatial capabilities would make nBCN_SQL genuinely unique in the FileMaker ecosystem, enabling location-based queries and geographic analysis directly within FileMaker solutions.

---

## Storage Strategy

### Well-Known Text (WKT) Format

- **Storage**: WKT strings stored in regular FileMaker text fields
- **Advantages**: 
  - Human-readable format
  - Industry standard (OGC specification)
  - Compatible with external GIS systems
  - No special field types required
- **Examples**:
  - Point: `POINT(30 10)`
  - LineString: `LINESTRING(30 10, 10 30, 40 40)`
  - Polygon: `POLYGON((30 10, 40 40, 20 40, 10 20, 30 10))`
  - MultiPoint: `MULTIPOINT((10 40), (40 30), (20 20), (30 10))`

---

## Implementation Architecture

### GEOS Library Integration

- **Library**: [GEOS (Geometry Engine, Open Source)](https://libgeos.org/)
- **Language**: C++ port of JTS (Java Topology Suite)
- **Capabilities**: Covers all standard spatial predicates and operations
- **Integration**: Compiled into the plugin as a static library
- **Performance**: All spatial math done in C++ within the plugin

### Spatial Operations

#### Predicates (True/False Tests)
- **Within**: Test if geometry A is completely inside geometry B
- **Intersects**: Test if geometries A and B have any points in common
- **Contains**: Test if geometry A completely contains geometry B
- **Touches**: Test if geometries have at least one boundary point in common
- **Crosses**: Test if geometries share some interior points
- **Overlaps**: Test if geometries share space but are not completely contained

#### Measurements
- **Distance**: Calculate shortest distance between two geometries
- **Area**: Calculate area of polygon geometries
- **Length**: Calculate length of line geometries
- **Perimeter**: Calculate perimeter of polygon geometries

#### Analysis
- **Buffer**: Create buffer zone around geometry
- **Intersection**: Find overlapping area of two geometries
- **Union**: Combine two geometries
- **Difference**: Subtract one geometry from another
- **SymDifference**: Find areas in either geometry but not both

---

## Proposed Functions

### Core Spatial Functions

```cpp
// Test if geometry is within boundary
SQL_GeoWithin ( wktGeometry ; wktBoundary )
// Returns: 1 (true) or 0 (false)

// Calculate distance between two points
SQL_GeoDistance ( wktPoint1 ; wktPoint2 ; unit )
// unit: "meters", "kilometers", "feet", "miles"
// Returns: numeric distance

// Test if geometries intersect
SQL_GeoIntersects ( wktA ; wktB )
// Returns: 1 (true) or 0 (false)

// Test if geometry contains another
SQL_GeoContains ( wktContainer ; wktContained )
// Returns: 1 (true) or 0 (false)

// Calculate area of polygon
SQL_GeoArea ( wktPolygon ; unit )
// unit: "square_meters", "square_kilometers", "square_feet", "acres"
// Returns: numeric area

// Calculate length of line
SQL_GeoLength ( wktLineString ; unit )
// unit: "meters", "kilometers", "feet", "miles"
// Returns: numeric length

// Create buffer around geometry
SQL_GeoBuffer ( wktGeometry ; distance ; unit )
// Returns: WKT string of buffered geometry

// Find intersection of two geometries
SQL_GeoIntersection ( wktA ; wktB )
// Returns: WKT string of intersection geometry

// Find union of two geometries
SQL_GeoUnion ( wktA ; wktB )
// Returns: WKT string of union geometry
```

### Utility Functions

```cpp
// Validate WKT string format
SQL_GeoValidate ( wktGeometry )
// Returns: 1 (valid) or 0 (invalid)

// Get geometry type
SQL_GeoType ( wktGeometry )
// Returns: "Point", "LineString", "Polygon", "MultiPoint", etc.

// Convert between coordinate systems
SQL_GeoTransform ( wktGeometry ; sourceEPSG ; targetEPSG )
// Returns: WKT string in target coordinate system

// Get bounding box
SQL_GeoBounds ( wktGeometry )
// Returns: "minX,minY,maxX,maxY" string
```

---

## Use Cases

### Location-Based Queries

```sql
-- Find all customers within 5km of a store
SELECT CustomerID, CustomerName 
FROM Customers 
WHERE SQL_GeoDistance(CustomerLocation, 'POINT(30.5 50.2)', 'kilometers') <= 5

-- Find all properties that intersect a flood zone
SELECT PropertyID, Address 
FROM Properties 
WHERE SQL_GeoIntersects(PropertyBoundary, 'POLYGON((...))') = 1
```

### Spatial Analysis

```sql
-- Calculate total area of all parks
SELECT SUM(SQL_GeoArea(ParkBoundary, 'hectares')) 
FROM Parks 
WHERE ParkType = 'Public'

-- Find delivery routes that cross a specific area
SELECT RouteID 
FROM DeliveryRoutes 
WHERE SQL_GeoIntersects(RoutePath, 'POLYGON((...))') = 1
```

---

## Performance Considerations

### Indexing Strategy

- **Spatial Indexing**: R-tree or quadtree indexing for faster spatial queries
- **B-tree Indexing**: Standard FileMaker indexing on coordinate fields
- **Hybrid Approach**: Combine spatial and attribute indexing

### Optimization

- **Bounding Box Pre-filter**: Quick rejection using bounding boxes
- **Geometry Simplification**: Reduce detail for large-scale analysis
- **Caching**: Cache frequently accessed spatial calculations
- **Batch Processing**: Process multiple geometries in single operations

---

## Coordinate Systems

### Supported Coordinate Systems

- **WGS84** (EPSG:4326) - GPS coordinates
- **Web Mercator** (EPSG:3857) - Web mapping
- **UTM Zones** - Local coordinate systems
- **State Plane** - US regional systems
- **Custom Projections** - User-defined coordinate systems

### Transformation

- **PROJ Library**: Use PROJ for coordinate system transformations
- **Built-in Transformations**: Common transformations built-in
- **Custom Definitions**: Support for PROJ string definitions

---

## Data Validation

### WKT Validation

- **Syntax Checking**: Validate WKT string format
- **Geometry Rules**: Ensure valid geometry (closed polygons, etc.)
- **Coordinate Validation**: Check for valid coordinate values
- **Error Messages**: Clear error descriptions for invalid data

### Data Quality

- **Topology Validation**: Check for self-intersections, holes
- **Precision Control**: Handle floating-point precision issues
- **Standardization**: Ensure consistent formatting

---

## Integration with FileMaker

### Field Types

- **Text Fields**: Store WKT strings
- **Number Fields**: Store coordinates separately if needed
- **Container Fields**: Store spatial data in GIS formats (optional)

### Script Integration

- **Script Steps**: Register spatial functions as script steps
- **Calculation Fields**: Use spatial functions in calculations
- **Value Lists**: Dynamic value lists based on spatial queries

### UI Considerations

- **Map Display**: Integration with web mapping services
- **Geometry Editing**: Tools for creating/editing geometries
- **Visualization**: Highlight spatial query results

---

## Implementation Plan

### Phase 1: Core Functions
- Basic spatial predicates (Within, Intersects, Distance)
- WKT parsing and validation
- GEOS library integration

### Phase 2: Advanced Functions
- Spatial analysis functions (Buffer, Union, Intersection)
- Coordinate system transformations
- Performance optimizations

### Phase 3: Integration Features
- Script step registration
- UI integration helpers
- Advanced indexing

---

## Testing Strategy

### Unit Tests
- WKT parsing validation
- Spatial calculation accuracy
- Error handling
- Performance benchmarks

### Integration Tests
- FileMaker integration
- Cross-platform compatibility
- Large dataset performance

### Real-World Tests
- Industry-standard test datasets
- Common use case scenarios
- Edge case handling

---

## Dependencies

### External Libraries
- **GEOS**: Geometry Engine, Open Source
- **PROJ**: Coordinate system transformations (optional)

### Build Requirements
- C++17 compiler
- CMake build system
- Static library compilation

---

## Future Enhancements

### Advanced Features
- 3D spatial operations
- Temporal spatial queries
- Real-time spatial updates
- Machine learning integration

### Performance
- GPU acceleration
- Distributed processing
- Advanced indexing algorithms

### Integration
- External GIS service APIs
- Real-time data feeds
- Cloud-based spatial processing

---

## Conclusion

The GIS features will establish nBCN_SQL as a unique and powerful solution for FileMaker developers needing spatial capabilities. By leveraging industry-standard libraries and formats, the plugin will provide robust, performant spatial analysis while maintaining compatibility with existing GIS workflows.
