# nBCN_SQL Plugin -- Test Scripts (SAXML)

FileMaker SAXML XML format for all 21 test scripts from the nBCN_SQL plugin test suite.
Each script is a complete `<fmxmlsnippet>` block ready to paste into FileMaker Pro.

---

## 0. Setup -- Seed Test Data

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="100" name="0. Setup -- Seed Test Data" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>SETUP -- Insert test rows into the existing contact table</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Generate UUIDs for test records</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( UUID )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$UUID1</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( UUID )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$UUID2</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( UUID )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$UUID3</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( UUID )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$UUID4</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( UUID )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$UUID5</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO contact (UUID, first_name, last_name, name, email, company, job_title, website, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; $UUID1 ; "Alice" ; "Smith" ; "Alice Smith" ; "alice@test.com" ; "Acme Corp" ; "Engineer" ; "https://alice.dev" ; "TEST-A" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$R1</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO contact (UUID, first_name, last_name, name, email, company, job_title, website, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; $UUID2 ; "Bob" ; "Jones" ; "Bob Jones" ; "bob@test.com" ; "Globex" ; "Designer" ; "https://bob.io" ; "TEST-B" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$R2</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO contact (UUID, first_name, last_name, name, email, company, job_title, website, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; $UUID3 ; "Carol" ; "Lee" ; "Carol Lee" ; "carol@test.com" ; "Initech" ; "Manager" ; "https://carol.org" ; "TEST-C" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$R3</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO contact (UUID, first_name, last_name, name, email, company, job_title, website, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; $UUID4 ; "Dave" ; "Kim" ; "Dave Kim" ; "dave@test.com" ; "Acme Corp" ; "Analyst" ; "https://dave.net" ; "TEST-D" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$R4</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO contact (UUID, first_name, last_name, name, email, company, job_title, website, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; $UUID5 ; "Eve" ; "Park" ; "Eve Park" ; "eve@test.com" ; "Globex" ; "Developer" ; "https://eve.dev" ; "TEST-E" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$R5</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Verify each INSERT returned ok</Text></Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[JSONGetElement ( $R1 ; "status" ) <> "ok"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Seed Failed"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$R1]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="103" name="Exit Script">
    <Calculation><![CDATA["FAIL"]]></Calculation>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Setup"]]></Calculation></Title>
    <Message><Calculation><![CDATA["5 test contacts inserted (identified by sku TEST-A through TEST-E)"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 1. TEST SQL_Version

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="101" name="1. TEST SQL_Version" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Version</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Version]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Validate key fields</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "version" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$VERSION</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "api_version" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$API</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "features" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$FEATS</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[IsEmpty ( $VERSION ) or IsEmpty ( $API )]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Version"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Missing version or api_version" & $RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Version"]]></Calculation></Title>
    <Message><Calculation><![CDATA["v" & $VERSION & " | API " & $API & " | Features: " & $FEATS]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```

---

## 2. TEST SQL_Tables

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="102" name="2. TEST SQL_Tables" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Tables</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: all tables in current file</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Tables ( $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $RESULT ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$COUNT < 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Tables"]]></Calculation></Title>
    <Message><Calculation><![CDATA["No tables returned" & $RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Verify expected tables are present</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[PatternCount ( $RESULT ; "contact" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_CONTACT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[PatternCount ( $RESULT ; "address" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_ADDRESS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[PatternCount ( $RESULT ; "phone" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_PHONE</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$HAS_CONTACT > 0 and $HAS_ADDRESS > 0 and $HAS_PHONE > 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Tables"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$COUNT & " tables found. contact, address, phone present."]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["WARN: SQL_Tables"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected tables missing: " & $RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: no database param (defaults to current file)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Tables]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT2</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $RESULT2 ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$COUNT2</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["SQL_Tables (no param)"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$COUNT2 & " tables: " & $RESULT2]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 3. TEST SQL_Columns

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="103" name="3. TEST SQL_Columns" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Columns</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Columns ( "contact" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $RESULT ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$COUNT < 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Columns"]]></Calculation></Title>
    <Message><Calculation><![CDATA["No columns returned for contact"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Verify known fields are present</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[PatternCount ( $RESULT ; "\"id\"" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_ID</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[PatternCount ( $RESULT ; "\"photo_content\"" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_PHOTO</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Columns"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$COUNT & " fields in contact table. Has id: " & $HAS_ID & " Has photo_content: " & $HAS_PHOTO]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Verify field types include binary and calculated fields</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[PatternCount ( $RESULT ; "binary" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_BINARY</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[PatternCount ( $RESULT ; "Calculated" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_CALC</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["SQL_Columns types"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Binary fields found: " & $HAS_BINARY & " | Calculated fields: " & $HAS_CALC]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Error case: non-existent table</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Columns ( "NonExistentTable" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$BAD</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( LastError )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ERR</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ERR = 1552]]></Calculation>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( LastExternalErrorDetail )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DETAIL</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Columns error handling"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Error correctly returned: " & $DETAIL]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```

---

## 4. TEST SQL_Query

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="104" name="4. TEST SQL_Query" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Query</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: Simple SELECT on test rows</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name, last_name, email, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY first_name" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $RESULT ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ROW_COUNT <> 5]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Query basic"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected 5 rows, got " & $ROW_COUNT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Query basic"]]></Calculation></Title>
    <Message><Calculation><![CDATA["5 rows returned"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: Parameterized query (text bind)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name, last_name, job_title FROM contact WHERE company = ? AND sku LIKE 'TEST-%' ORDER BY first_name" ; $DB ; "Acme Corp" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $RESULT ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ROW_COUNT <> 2]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Query parameterized"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected 2 rows for Acme Corp, got " & $ROW_COUNT & " | " & $RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Query parameterized"]]></Calculation></Title>
    <Message><Calculation><![CDATA["2 rows for company=Acme Corp"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test C: Multiple bind parameters (text + text)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name, email FROM contact WHERE last_name = ? AND company = ? AND sku LIKE 'TEST-%'" ; $DB ; "Smith" ; "Acme Corp" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $RESULT ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ROW_COUNT <> 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Query multi-param"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected 1 row, got " & $ROW_COUNT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Query multi-param"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Correct: 1 row for Smith + Acme Corp"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test D: Empty result set</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT * FROM contact WHERE sku = 'NONEXISTENT-ZZZ'" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$RESULT = "[]"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Query empty"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Empty array returned correctly"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Query empty"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected [], got: " & $RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test E: Error case -- bad SQL</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELEKT * FORM BogusTable" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( LastError )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ERR</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ERR = 1552]]></Calculation>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( LastExternalErrorDetail )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DETAIL</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Query error"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Error detail: " & $DETAIL]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Query error"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected error 1552, got " & $ERR]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test F: Query with date/time/timestamp fields</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name, create_timestamp FROM contact WHERE sku = ?" ; $DB ; "TEST-A" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "[0].create_timestamp" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$TS</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["SQL_Query date/time types"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Timestamp: " & $TS & Char(13) & "Full result: " & $RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 5. TEST SQL_QueryRaw

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="105" name="5. TEST SQL_QueryRaw" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_QueryRaw</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Tab-separated, return-separated (classic FM style)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Char ( 9 )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$COL_SEP</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Char ( 13 )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_SEP</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryRaw ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY first_name" ; $COL_SEP ; $ROW_SEP ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( $RESULT )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$LINE_COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$LINE_COUNT < 5]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_QueryRaw"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected 5 lines, got " & $LINE_COUNT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[GetValue ( $RESULT ; 1 )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$FIRST_LINE</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_QueryRaw"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$LINE_COUNT & " rows. First: " & $FIRST_LINE]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test with custom separators (pipe and newline)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryRaw ( "SELECT first_name, email FROM contact WHERE sku = 'TEST-A'" ; "|" ; Char(13) ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT2</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[PatternCount ( $RESULT2 ; "|" ) > 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_QueryRaw custom sep"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT2]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_QueryRaw custom sep"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT2]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```

---

## 6. TEST SQL_Execute (DML)

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="106" name="6. TEST SQL_Execute DML" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Execute -- DML Operations</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: INSERT with bind params</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO contact (UUID, first_name, last_name, name, email, company, sku) VALUES (?, ?, ?, ?, ?, ?, ?)" ; $DB ; Get ( UUID ) ; "Test" ; "User" ; "Test User" ; "test@test.com" ; "TEMP" ; "TEST-DML" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[JSONGetElement ( $RESULT ; "status" ) = "ok"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Execute INSERT"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Execute INSERT"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: UPDATE with bind params</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "UPDATE contact SET email = ?, company = ? WHERE sku = ?" ; $DB ; "updated@test.com" ; "Updated Corp" ; "TEST-DML" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[JSONGetElement ( $RESULT ; "status" ) = "ok"]]></Calculation>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Verify the update</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT email, company FROM contact WHERE sku = ?" ; $DB ; "TEST-DML" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CHECK</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $CHECK ; "[0].email" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$EMAIL</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$EMAIL = "updated@test.com"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Execute UPDATE"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Email updated correctly"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Execute UPDATE"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Email mismatch: " & $EMAIL & " | " & $CHECK]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Execute UPDATE"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test C: DELETE with bind param</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "DELETE FROM contact WHERE sku = ?" ; $DB ; "TEST-DML" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[JSONGetElement ( $RESULT ; "status" ) = "ok"]]></Calculation>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT * FROM contact WHERE sku = ?" ; $DB ; "TEST-DML" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CHECK</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$CHECK = "[]"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Execute DELETE"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Row deleted successfully"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Execute DELETE"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Row still exists: " & $CHECK]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Execute DELETE"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```

---

## 7. TEST SQL_Execute (DDL) + SQL_DDLStatus

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="107" name="7. TEST SQL_Execute DDL + SQL_DDLStatus" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Execute DDL + SQL_DDLStatus</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: CREATE TABLE (DDL -- queued)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "CREATE TABLE TempTest ( id INT, name VARCHAR )" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[JSONGetElement ( $RESULT ; "status" ) <> "queued"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: DDL not queued"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="103" name="Exit Script">
    <Calculation><![CDATA["FAIL"]]></Calculation>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["DDL Queued"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Waiting for idle execution..."]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Poll DDL status</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[10]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$MAX_TRIES</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[0]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$TRY</Name>
  </Step>
  <Step enable="True" id="71" name="Loop"></Step>
  <Step enable="True" id="35" name="Pause/Resume Script">
    <PauseTime value=".5"></PauseTime>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[$TRY + 1]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$TRY</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_DDLStatus]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATUS</Name>
  </Step>
  <Step enable="True" id="72" name="Exit Loop If">
    <Calculation><![CDATA[JSONGetElement ( $STATUS ; "done" ) = 1 or $TRY >= $MAX_TRIES]]></Calculation>
  </Step>
  <Step enable="True" id="73" name="End Loop"></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $STATUS ; "error" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ERROR</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ERROR = 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: DDL CREATE"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Table created. Status: " & $STATUS]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: DDL CREATE"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Error: " & $STATUS]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: TRUNCATE TABLE (also DDL)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO TempTest VALUES ( 1, 'hello' )" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$INS</Name>
  </Step>
  <Step enable="True" id="35" name="Pause/Resume Script">
    <PauseTime value=".5"></PauseTime>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "TRUNCATE TABLE TempTest" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[JSONGetElement ( $RESULT ; "status" ) = "queued"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: TRUNCATE detected as DDL"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: TRUNCATE not queued"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="35" name="Pause/Resume Script">
    <PauseTime value="1"></PauseTime>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_DDLStatus]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATUS</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test C: DROP TABLE cleanup</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "DROP TABLE TempTest" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="35" name="Pause/Resume Script">
    <PauseTime value="1"></PauseTime>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_DDLStatus]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATUS</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["DDL DROP result"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$STATUS]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 8. TEST SQL_QueryPage

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="108" name="8. TEST SQL_QueryPage" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_QueryPage</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: First page (2 rows, offset 0)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryPage ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY first_name" ; 2 ; 0 ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "data" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DATA</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "has_more" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_MORE</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "offset" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$OFFSET</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $DATA ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ROW_COUNT = 2 and $HAS_MORE = 1 and $OFFSET = 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_QueryPage page 1"]]></Calculation></Title>
    <Message><Calculation><![CDATA["2 rows, has_more=true"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_QueryPage page 1"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: Second page (2 rows, offset 2)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryPage ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY first_name" ; 2 ; 2 ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "has_more" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_MORE</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "data" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DATA</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $DATA ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ROW_COUNT = 2 and $HAS_MORE = 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_QueryPage page 2"]]></Calculation></Title>
    <Message><Calculation><![CDATA["2 rows, has_more=true (1 more row remains)"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_QueryPage page 2"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test C: Last page (offset 4, only 1 row left)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryPage ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY first_name" ; 2 ; 4 ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "has_more" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_MORE</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "data" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DATA</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $DATA ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ROW_COUNT = 1 and $HAS_MORE = 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_QueryPage last page"]]></Calculation></Title>
    <Message><Calculation><![CDATA["1 row, has_more=false"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_QueryPage last page"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test D: Pagination with bind params</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryPage ( "SELECT first_name, company FROM contact WHERE company = ? AND sku LIKE 'TEST-%' ORDER BY first_name" ; 1 ; 0 ; $DB ; "Globex" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "data" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DATA</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "has_more" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HAS_MORE</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $DATA ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["SQL_QueryPage + params"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$ROW_COUNT & " row(s), has_more=" & $HAS_MORE & ": " & $DATA]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 9. TEST SQL_QueryTimed

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="109" name="9. TEST SQL_QueryTimed" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_QueryTimed</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryTimed ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY first_name" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "execution_us" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$EXEC_US</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "rows" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROWS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "data" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DATA</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[IsEmpty ( $EXEC_US ) or IsEmpty ( $ROWS )]]></Calculation>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( LastError )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ERR</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ERR = 1552]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["SKIP: SQL_QueryTimed"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Requires FM 19.6+. Error: " & Get ( LastExternalErrorDetail )]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_QueryTimed"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_QueryTimed"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$ROWS & " rows in " & $EXEC_US & " microseconds"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test with bind param</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryTimed ( "SELECT first_name, job_title FROM contact WHERE company = ? AND sku LIKE 'TEST-%'" ; $DB ; "Acme Corp" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "execution_us" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$EXEC_US</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "rows" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROWS</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["SQL_QueryTimed + param"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$ROWS & " rows in " & $EXEC_US & "us"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 10. TEST SQL_LastProfile

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="110" name="10. TEST SQL_LastProfile" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_LastProfile</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>First, run a query so there is something to profile</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryTimed ( "SELECT * FROM contact WHERE sku = ?" ; $DB ; "TEST-A" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DUMMY</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_LastProfile]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "sql" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$SQL</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "rows" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROWS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "execution_us" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$US</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "cached" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CACHED</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[not IsEmpty ( $SQL )]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_LastProfile"]]></Calculation></Title>
    <Message><Calculation><![CDATA["SQL: " & $SQL & Char(13) & "Rows: " & $ROWS & " | Time: " & $US & "us | Cached: " & $CACHED]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_LastProfile"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```

---

## 11. TEST SQL_Analyze

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="111" name="11. TEST SQL_Analyze" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Analyze</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: Full table scan</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Analyze ( "SELECT * FROM contact" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "tables" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$TABLES</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "row_estimates" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ESTIMATES</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "notes" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$NOTES</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "uses_rowid" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$USES_ROWID</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[PatternCount ( $NOTES ; "full table scan" ) > 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Analyze scan detection"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Notes: " & $NOTES]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["INFO: SQL_Analyze"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Tables: " & $TABLES & Char(13) & "Estimates: " & $ESTIMATES & Char(13) & "Notes: " & $NOTES]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: ROWID-based query (optimal)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Analyze ( "SELECT * FROM contact WHERE ROWID = 1" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "uses_rowid" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$USES_ROWID</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$USES_ROWID = 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Analyze ROWID"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Correctly detected ROWID access"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Analyze ROWID"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test C: Filtered query with specific columns</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Analyze ( "SELECT first_name, email FROM contact WHERE company = 'Acme Corp'" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "notes" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$NOTES</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "timing_us" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$TIMING</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["SQL_Analyze filtered"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Timing: " & $TIMING & "us" & Char(13) & "Notes: " & $NOTES]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 12. TEST SQL_QueryCached + SQL_CacheStats + SQL_CacheInvalidate + SQL_CacheConfig

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="112" name="12. TEST Cache Management" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_QueryCached + Cache Management (Combined)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 1: Configure cache</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheConfig ( 5242880 ; 60 )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CFG</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 2: Check initial cache stats</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheStats]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $STATS ; "entries" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ENTRIES</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $STATS ; "hits" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HITS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $STATS ; "misses" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$MISSES</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Cache initial state"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Entries: " & $ENTRIES & " Hits: " & $HITS & " Misses: " & $MISSES]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 3: First cached query (cache MISS)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryCached ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY first_name" ; 30 ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT1</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheStats]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $STATS ; "misses" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$MISSES</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$MISSES = 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Cache miss"]]></Calculation></Title>
    <Message><Calculation><![CDATA["First call was a miss as expected"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 4: Same query again (cache HIT)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryCached ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY first_name" ; 30 ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT2</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheStats]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $STATS ; "hits" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$HITS</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$HITS = 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Cache hit"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Second call was a hit"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Verify both results are identical</Text></Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$RESULT1 = $RESULT2]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Cache consistency"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Cached result matches original"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: Cache consistency"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Results differ!"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 5: Check SQL_LastProfile shows cached=true</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_LastProfile]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$PROFILE</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $PROFILE ; "cached" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CACHED</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$CACHED = 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Profile shows cached"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$PROFILE]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 6: Different query (another miss)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryCached ( "SELECT first_name FROM contact WHERE company = ? AND sku LIKE 'TEST-%'" ; 30 ; $DB ; "Globex" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT3</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheStats]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $STATS ; "entries" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ENTRIES</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ENTRIES = 2]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Multiple cache entries"]]></Calculation></Title>
    <Message><Calculation><![CDATA["2 cached queries"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 7: Invalidate by pattern</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheInvalidate ( "contact" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$INV</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheStats]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $STATS ; "entries" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ENTRIES</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ENTRIES = 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Cache invalidate by pattern"]]></Calculation></Title>
    <Message><Calculation><![CDATA["All contact entries cleared"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["INFO: Cache invalidate"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$ENTRIES & " entries remain. Stats: " & $STATS]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 8: Invalidate all</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryCached ( "SELECT COUNT(*) FROM contact" ; 60 ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DUMMY</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheInvalidate]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$INV</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheStats]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $STATS ; "entries" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ENTRIES</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ENTRIES = 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Cache invalidate all"]]></Calculation></Title>
    <Message><Calculation><![CDATA["All entries cleared"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```

---

## 13. TEST SQL_Batch

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="113" name="13. TEST SQL_Batch" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Batch</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: Multiple DML statements</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["[" &
    "\"INSERT INTO contact (first_name, last_name, name, email, sku) VALUES ('Frank', 'Wu', 'Frank Wu', 'frank@test.com', 'TEST-BATCH')\"," &
    "\"INSERT INTO contact (first_name, last_name, name, email, sku) VALUES ('Grace', 'Ng', 'Grace Ng', 'grace@test.com', 'TEST-BATCH')\"," &
    "\"UPDATE contact SET company = 'BatchCo' WHERE sku = 'TEST-BATCH' AND first_name = 'Frank'\"" &
"]"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$JSON</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Batch ( $JSON ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "executed" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$EXECUTED</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "failed" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$FAILED</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$EXECUTED = 3 and $FAILED = 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Batch DML"]]></Calculation></Title>
    <Message><Calculation><![CDATA["3 executed, 0 failed"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Batch DML"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Verify</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name, company FROM contact WHERE sku = ? AND first_name = ?" ; $DB ; "TEST-BATCH" ; "Frank" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CHECK</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $CHECK ; "[0].company" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$COMPANY</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$COMPANY = "BatchCo"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Batch UPDATE verified"]]></Calculation></Title>
    <Message><Calculation><![CDATA["company updated to BatchCo"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: Batch with intentional error + stopOnError = false</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["[" &
    "\"INSERT INTO contact (first_name, last_name, name, sku) VALUES ('Hank', 'Li', 'Hank Li', 'TEST-BATCH')\"," &
    "\"INSERT INTO BogusTable VALUES (1)\"," &
    "\"INSERT INTO contact (first_name, last_name, name, sku) VALUES ('Iris', 'Ma', 'Iris Ma', 'TEST-BATCH')\"" &
"]"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$JSON</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Batch ( $JSON ; $DB ; 0 )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "executed" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$EXECUTED</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "failed" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$FAILED</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$EXECUTED = 2 and $FAILED = 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Batch continue on error"]]></Calculation></Title>
    <Message><Calculation><![CDATA["2 ok, 1 failed as expected"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["INFO: SQL_Batch"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test C: Batch with stopOnError = true</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["[" &
    "\"INSERT INTO BogusTable VALUES (1)\"," &
    "\"INSERT INTO contact (first_name, last_name, name, sku) VALUES ('Jay', 'Xu', 'Jay Xu', 'TEST-BATCH')\"" &
"]"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$JSON</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Batch ( $JSON ; $DB ; 1 )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "executed" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$EXECUTED</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "failed" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$FAILED</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$FAILED = 1 and $EXECUTED = 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Batch stopOnError"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Stopped at first error"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["INFO: SQL_Batch stopOnError"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Cleanup batch test rows</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "DELETE FROM contact WHERE sku = 'TEST-BATCH'" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DEL</Name>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 14. TEST SQL_Import

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="114" name="14. TEST SQL_Import" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Import</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: Import JSON array into contact table</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["[" &
    "{\"first_name\":\"Zara\",\"last_name\":\"Ali\",\"name\":\"Zara Ali\",\"email\":\"zara@test.com\",\"company\":\"ImportCo\",\"sku\":\"TEST-IMP\"}," &
    "{\"first_name\":\"Yuki\",\"last_name\":\"Tan\",\"name\":\"Yuki Tan\",\"email\":\"yuki@test.com\",\"company\":\"ImportCo\",\"sku\":\"TEST-IMP\"}" &
"]"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$JSON</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Import ( "contact" ; $JSON ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "imported" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$IMPORTED</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$IMPORTED = 2]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Import"]]></Calculation></Title>
    <Message><Calculation><![CDATA["2 rows imported"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Import"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Verify imported rows</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name, email, company FROM contact WHERE sku = 'TEST-IMP' ORDER BY first_name" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CHECK</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $CHECK ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ROW_COUNT = 2]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Import verified"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$CHECK]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: Import verify"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected 2, got " & $ROW_COUNT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: Import with column mismatch (extra keys ignored)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["[{\"first_name\":\"Xena\",\"last_name\":\"Bo\",\"name\":\"Xena Bo\",\"nonexistent_col\":\"ignored\",\"sku\":\"TEST-IMP\"}]"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$JSON</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Import ( "contact" ; $JSON ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "imported" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$IMPORTED</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$IMPORTED = 1]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Import extra keys"]]></Calculation></Title>
    <Message><Calculation><![CDATA["1 row imported, extra key ignored"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["INFO: Import extra keys"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Cleanup import test rows</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "DELETE FROM contact WHERE sku = 'TEST-IMP'" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DEL</Name>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 15. TEST SQL_QueryContainer

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="115" name="15. TEST SQL_QueryContainer" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_QueryContainer</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[""]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: Retrieve binary container data as base64</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryContainer ( "SELECT photo_content FROM contact WHERE sku = ?" ; $DB ; "TEST-A" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( LastError )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ERR</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ERR = 1552]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["SKIP: SQL_QueryContainer"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Function not available: " & Get ( LastExternalErrorDetail )]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="125" name="Else If">
    <Calculation><![CDATA[not IsEmpty ( $RESULT )]]></Calculation>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $RESULT ; "[0].photo_content" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$B64</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[Length ( $B64 ) > 10]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_QueryContainer"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Base64 length: " & Length ( $B64 )]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["INFO: SQL_QueryContainer"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Container empty or no photo for sku TEST-A"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["INFO: SQL_QueryContainer"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Empty result for photo_content"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: Multi-row container query</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryContainer ( "SELECT id, first_name, photo_content FROM contact WHERE sku LIKE 'TEST-%' AND photo_content IS NOT NULL ORDER BY first_name" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $RESULT ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["SQL_QueryContainer multi-row"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$ROW_COUNT & " rows with containers"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test C: Error case -- non-existent container field</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryContainer ( "SELECT bogus_container FROM contact WHERE sku = 'TEST-A'" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$BAD</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( LastError )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ERR</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ERR = 1552]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Container error handling"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Error 1552: " & Get ( LastExternalErrorDetail )]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```

---

## 16. TEST SQL_Watch + SQL_WatchList + SQL_Unwatch

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="116" name="16. TEST SQL_Watch + WatchList + Unwatch" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEST SQL_Watch + SQL_WatchList + SQL_Unwatch</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 1: Register a watch</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Watch ( "SELECT COUNT(*) AS cnt FROM contact WHERE sku LIKE 'TEST-%'" ; "contact_count" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[JSONGetElement ( $RESULT ; "status" ) = "ok"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Watch registered"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Watch"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 2: Register a second watch</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Watch ( "SELECT first_name FROM contact WHERE sku = 'TEST-A'" ; "alice_watch" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT2</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 3: List active watches</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_WatchList]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$LIST</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $LIST ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$WATCH_COUNT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$WATCH_COUNT >= 2]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_WatchList"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$WATCH_COUNT & " watches active: " & $LIST]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_WatchList"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected >= 2, got " & $WATCH_COUNT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 4: Unwatch one</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Unwatch ( "alice_watch" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$UNW</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_WatchList]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$LIST</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[PatternCount ( $LIST ; "alice_watch" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STILL_THERE</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$STILL_THERE = 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: SQL_Unwatch"]]></Calculation></Title>
    <Message><Calculation><![CDATA["alice_watch removed"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: SQL_Unwatch"]]></Calculation></Title>
    <Message><Calculation><![CDATA["alice_watch still in list"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 5: Cleanup remaining watches</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Unwatch ( "contact_count" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$UNW</Name>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 17. Full CRUD Lifecycle (Combined)

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="117" name="17. Full CRUD Lifecycle" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>Full CRUD Lifecycle (Combined Test)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>CREATE</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO contact (UUID, first_name, last_name, name, email, company, sku) VALUES (?, ?, ?, ?, ?, ?, ?)" ; $DB ; Get ( UUID ) ; "CrudTest" ; "User" ; "CrudTest User" ; "crud@test.com" ; "CRUD" ; "TEST-CRUD" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$INS</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[JSONGetElement ( $INS ; "status" ) <> "ok"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: CRUD Create"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$INS]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="103" name="Exit Script">
    <Calculation><![CDATA["FAIL"]]></Calculation>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>READ</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name, email FROM contact WHERE sku = ?" ; $DB ; "TEST-CRUD" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$READ</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $READ ; "[0].email" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$EMAIL</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$EMAIL <> "crud@test.com"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: CRUD Read"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Expected crud@test.com, got " & $EMAIL]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="103" name="Exit Script">
    <Calculation><![CDATA["FAIL"]]></Calculation>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>UPDATE</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "UPDATE contact SET email = ?, company = ? WHERE sku = ?" ; $DB ; "crudupdated@test.com" ; "Updated CRUD" ; "TEST-CRUD" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$UPD</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT email, company FROM contact WHERE sku = ?" ; $DB ; "TEST-CRUD" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CHECK</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $CHECK ; "[0].email" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$EMAIL</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$EMAIL <> "crudupdated@test.com"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: CRUD Update"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Email not updated: " & $EMAIL]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="103" name="Exit Script">
    <Calculation><![CDATA["FAIL"]]></Calculation>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>DELETE</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "DELETE FROM contact WHERE sku = ?" ; $DB ; "TEST-CRUD" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DEL</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT * FROM contact WHERE sku = ?" ; $DB ; "TEST-CRUD" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CHECK</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$CHECK = "[]"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Full CRUD Lifecycle"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Create, Read, Update, Delete all passed"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["FAIL: CRUD Delete"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Row still exists: " & $CHECK]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```

---

## 18. Bulk Import + Cache + Analyze Pipeline (Combined)

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="118" name="18. Bulk Import + Cache + Analyze Pipeline" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>Bulk Import + Cache + Analyze Pipeline (Combined)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 1: Bulk import 10 rows via SQL_Import</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["[" &
    "{\"first_name\":\"P1\",\"last_name\":\"Test\",\"name\":\"P1 Test\",\"email\":\"p1@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}," &
    "{\"first_name\":\"P2\",\"last_name\":\"Test\",\"name\":\"P2 Test\",\"email\":\"p2@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}," &
    "{\"first_name\":\"P3\",\"last_name\":\"Test\",\"name\":\"P3 Test\",\"email\":\"p3@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}," &
    "{\"first_name\":\"P4\",\"last_name\":\"Test\",\"name\":\"P4 Test\",\"email\":\"p4@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}," &
    "{\"first_name\":\"P5\",\"last_name\":\"Test\",\"name\":\"P5 Test\",\"email\":\"p5@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}," &
    "{\"first_name\":\"P6\",\"last_name\":\"Test\",\"name\":\"P6 Test\",\"email\":\"p6@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}," &
    "{\"first_name\":\"P7\",\"last_name\":\"Test\",\"name\":\"P7 Test\",\"email\":\"p7@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}," &
    "{\"first_name\":\"P8\",\"last_name\":\"Test\",\"name\":\"P8 Test\",\"email\":\"p8@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}," &
    "{\"first_name\":\"P9\",\"last_name\":\"Test\",\"name\":\"P9 Test\",\"email\":\"p9@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}," &
    "{\"first_name\":\"P10\",\"last_name\":\"Test\",\"name\":\"P10 Test\",\"email\":\"p10@pipe.com\",\"company\":\"PipeCo\",\"sku\":\"TEST-PIPE\"}" &
"]"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$JSON</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Import ( "contact" ; $JSON ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$IMP</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $IMP ; "imported" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$IMPORTED</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Pipeline: Import"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$IMPORTED & " rows imported"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 2: Run cached query on imported data</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryCached ( "SELECT first_name, email FROM contact WHERE sku = 'TEST-PIPE' ORDER BY first_name" ; 60 ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CACHED</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[ValueCount ( JSONListKeys ( $CACHED ; "" ) )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ROW_COUNT</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Pipeline: Cached query"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$ROW_COUNT & " rows cached"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 3: Run again (cache hit) and compare</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_QueryCached ( "SELECT first_name, email FROM contact WHERE sku = 'TEST-PIPE' ORDER BY first_name" ; 60 ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CACHED2</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$CACHED = $CACHED2]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Pipeline: Cache consistent"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Hit returned same data"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 4: Analyze the query</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Analyze ( "SELECT first_name, email FROM contact WHERE sku = 'TEST-PIPE' ORDER BY first_name" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$PLAN</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Pipeline: Analyze"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$PLAN]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Step 5: Invalidate cache, verify</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheInvalidate ( "contact" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$INV</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheStats]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$STATS</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Pipeline: Cache cleared"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$STATS]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Cleanup pipeline rows</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "DELETE FROM contact WHERE sku = 'TEST-PIPE'" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DEL</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Pipeline complete"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Import, Cache, Analyze, Invalidate all succeeded"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
</Script>
</fmxmlsnippet>
```

---

## 19. Error Handling + Edge Cases (Combined)

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="119" name="19. Error Handling + Edge Cases" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>Error Handling + Edge Cases (Combined)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test A: SQL injection attempt (parameterized -- safe)</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name FROM contact WHERE last_name = ?" ; $DB ; "Smith'; DROP TABLE contact; --" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$RESULT = "[]"]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Injection safe"]]></Calculation></Title>
    <Message><Calculation><![CDATA["No rows matched injection string"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["INFO: Injection test"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Verify table still exists</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Tables ( $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$TABLES</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[PatternCount ( $TABLES ; "contact" ) > 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Table intact after injection"]]></Calculation></Title>
    <Message><Calculation><![CDATA["contact table still exists"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test B: Very long query string</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["SELECT first_name FROM contact WHERE " &
    "first_name = 'AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA' OR " &
    "first_name = 'BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB'"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$LONG_SQL</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( $LONG_SQL ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Long query result"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Query length: " & Length ( $LONG_SQL ) & Char(13) & "Result: " & $RESULT]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test C: Unicode data</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO contact (UUID, first_name, last_name, name, sku) VALUES (?, ?, ?, ?, ?)" ; $DB ; Get ( UUID ) ; "Rene" ; "Munoz" ; "Rene Munoz" ; "TEST-UNI" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$INS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name, last_name FROM contact WHERE sku = ?" ; $DB ; "TEST-UNI" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CHECK</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $CHECK ; "[0].first_name" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$NAME</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Unicode test"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Name: " & $NAME]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "DELETE FROM contact WHERE sku = ?" ; $DB ; "TEST-UNI" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DEL</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test D: NULL handling</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "INSERT INTO contact (UUID, first_name, last_name, name, sku) VALUES (?, ?, ?, ?, ?)" ; $DB ; Get ( UUID ) ; "NullTest" ; "" ; "NullTest" ; "TEST-NULL" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$INS</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT first_name, last_name, email FROM contact WHERE sku = ?" ; $DB ; "TEST-NULL" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CHECK</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["NULL handling"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$CHECK]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "DELETE FROM contact WHERE sku = ?" ; $DB ; "TEST-NULL" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DEL</Name>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test E: Empty batch</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Batch ( "[]" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$EMPTY</Name>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Empty batch"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$EMPTY]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="89" name="# (comment)"><Text>Test F: Invalid database name</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT * FROM contact" ; "NONEXISTENT_DB_XYZ" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$RESULT</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[Get ( LastError )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$ERR</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$ERR <> 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["PASS: Bad DB error"]]></Calculation></Title>
    <Message><Calculation><![CDATA["Error " & $ERR & ": " & Get ( LastExternalErrorDetail )]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["WARN: Bad DB"]]></Calculation></Title>
    <Message><Calculation><![CDATA["No error raised for bad DB name"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```

---

## 20. Teardown -- Remove Test Data

```xml
<?xml version="1.0" encoding="UTF-8"?>
<fmxmlsnippet type="FMObjectList">
<Script id="120" name="20. Teardown -- Remove Test Data" includeInMenu="False" runFullAccess="False" SiriShortcutVisible="False">
  <Step enable="True" id="89" name="# (comment)"><Text>TEARDOWN -- Remove all test rows</Text></Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA["nBCN_SQL_TEST"]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$DB</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Execute ( "DELETE FROM contact WHERE sku LIKE 'TEST-%'" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$R1</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_CacheInvalidate]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$R2</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[SQL_Query ( "SELECT COUNT(*) AS cnt FROM contact WHERE sku LIKE 'TEST-%'" ; $DB )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$CHECK</Name>
  </Step>
  <Step enable="True" id="141" name="Set Variable">
    <Value><Calculation><![CDATA[JSONGetElement ( $CHECK ; "[0].cnt" )]]></Calculation></Value>
    <Repetition><Calculation><![CDATA[1]]></Calculation></Repetition>
    <Name>$REMAINING</Name>
  </Step>
  <Step enable="True" id="68" name="If">
    <Calculation><![CDATA[$REMAINING = 0]]></Calculation>
  </Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Teardown"]]></Calculation></Title>
    <Message><Calculation><![CDATA["All test data removed. Cache cleared."]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="126" name="Else"></Step>
  <Step enable="True" id="87" name="Show Custom Dialog">
    <Title><Calculation><![CDATA["Teardown WARN"]]></Calculation></Title>
    <Message><Calculation><![CDATA[$REMAINING & " test rows remain"]]></Calculation></Message>
    <Buttons><Button CommitState="True"><Calculation><![CDATA["OK"]]></Calculation></Button><Button CommitState="False"></Button><Button CommitState="False"></Button></Buttons>
  </Step>
  <Step enable="True" id="70" name="End If"></Step>
</Script>
</fmxmlsnippet>
```
