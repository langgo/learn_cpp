fn main() {
    let rows = ["header", "ok", "warn", "ok", "ok", "warn", "done"];
    let mut cursor = rows.into_iter();
    cursor.next();
    let first = cursor.position(|row| row == "warn").unwrap();
    let second = cursor.position(|row| row == "warn").unwrap();
    println!("relative={first},{second} next={:?}", cursor.next());
    let mut numbered = rows.into_iter().enumerate();
    numbered.next();
    let first = numbered.find(|&(_, row)| row == "warn").unwrap().0 + 1;
    let second = numbered.find(|&(_, row)| row == "warn").unwrap().0 + 1;
    println!("lines={first},{second} next={:?}", numbered.next().map(|(_, row)| row));
}
