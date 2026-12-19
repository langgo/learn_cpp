fn twice<F: FnMut() -> i32>(next: &mut F) -> (i32, i32) {
    (next(), next())
}

fn numbered<F>(callback: F) -> F
where
    F: for<'a> FnMut(&'a str) -> (usize, &'a str),
{
    callback
}

fn main() {
    let mut counter = 0;
    let pair = twice(&mut || {
        counter += 1;
        counter
    });
    println!("pair={pair:?}, counter={counter}");

    let mut label = String::from("note");
    let mut visit = 0;
    let mut preview = numbered(move |text| {
        visit += 1;
        (visit, text)
    });
    let (visit, text) = preview(&label);
    println!("preview {visit}: {text}");
    label.push_str("!");
    let (visit, text) = preview(&label);
    println!("preview {visit}: {text}");
}
