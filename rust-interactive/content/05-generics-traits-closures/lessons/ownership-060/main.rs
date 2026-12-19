fn first<'a, 'b>(x: &'a String, y: &'b String) -> &'a String {
    println!("other={}", y);
    x
}

fn main() {
    let kept = String::from("retained");
    let result;
    {
        let temporary = String::from("short");
        result = first(&kept, &temporary);
    }
    println!("result={}", result);
}
