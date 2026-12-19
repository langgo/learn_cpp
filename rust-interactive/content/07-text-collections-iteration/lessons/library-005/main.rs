fn main() {
    let text = "A中B";
    for (offset, scalar) in text.char_indices() {
        let end = offset + scalar.len_utf8();
        println!("offset={offset}, scalar={scalar}, slice={}", &text[offset..end]);
    }
}
