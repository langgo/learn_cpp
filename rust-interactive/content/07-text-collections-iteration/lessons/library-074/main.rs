use std::borrow::Cow;

fn main() {
    let original = String::from("rust");
    let mut text: Cow<'_, str> = Cow::Borrowed(&original);
    println!("before_borrowed={}", matches!(&text, Cow::Borrowed(_)));
    text.to_mut().push('!');
    println!("after_owned={}", matches!(&text, Cow::Owned(_)));
    let owned = text.into_owned();
    println!("owned={owned}, original={original}");

    for input in [vec![b'x', b'y'], vec![b'x', 0xff]] {
        let repaired = {
            let bytes = input;
            let view = String::from_utf8_lossy(&bytes);
            println!("now={view}");
            match view {
                Cow::Borrowed(_) => None,
                Cow::Owned(text) => Some(text),
            }
        };
        println!("repaired={repaired:?}");
    }
}
