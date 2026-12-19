use std::rc::Rc;

#[derive(Debug, PartialEq)]
struct Doc {
    title: Rc<String>,
    body: Rc<String>,
}

fn main() {
    let a = Doc {
        title: Rc::new(String::from("note")),
        body: Rc::new(String::from("v1")),
    };
    let b = Doc {
        title: Rc::new(String::from("note")),
        body: Rc::new(String::from("v1")),
    };
    println!("derived eq = {}", a == b);
    println!("title ptr_eq = {}", Rc::ptr_eq(&a.title, &b.title));

    let c = Doc {
        title: Rc::clone(&a.title),
        body: Rc::clone(&a.body),
    };
    println!("shared eq = {}", a == c);
    println!("shared ptr_eq = {}", Rc::ptr_eq(&a.title, &c.title));
}
