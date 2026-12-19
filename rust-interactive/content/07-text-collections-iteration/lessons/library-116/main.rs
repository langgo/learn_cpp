fn main() {
    let mut text = String::from(" a b\tc\n d ");
    text.retain(|c| !c.is_whitespace());
    println!("text=[{text}]");

    let mut items: Vec<String> = vec!["report one".to_string(), "draft".to_string(), "report three".to_string()];
    let mut visited = 0;
    items.retain(|item| {
        visited += 1;
        !item.contains("draft")
    });
    println!("items={items:?} visited={visited}");
    let mut first = vec![String::from("report one")];
    first.retain(|item| item.trim() == item.as_str());
    println!("first={first:?}");
}
