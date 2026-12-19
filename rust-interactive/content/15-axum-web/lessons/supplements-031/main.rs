use axum::{Router, body::Body, extract::{Form, Query}, http::Request, routing::get};
use serde::Deserialize;
use tower::ServiceExt;
#[derive(Deserialize)]
struct Page { limit: Option<u32> }
async fn list(Query(page): Query<Page>) -> String { format!("limit={}", page.limit.unwrap_or(10)) }
async fn form(Form(page): Form<Page>) -> String { format!("limit={}", page.limit.unwrap_or(10)) }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new()
        .route("/tasks", get(list))
        .route("/form", get(form).post(form));
    for path in ["/tasks", "/tasks?limit=2", "/tasks?limit="] {
        let response = app.clone().oneshot(Request::builder().uri(path).body(Body::empty()).unwrap()).await.unwrap();
        println!("{path} {}", response.status().as_u16());
    }

    for (method, label, media_type) in [
        ("GET", "query", "text/plain"),
        ("POST", "form", "application/x-www-form-urlencoded"),
        ("POST", "plain", "text/plain"),
    ] {
        let request = Request::builder().method(method).uri("/form?limit=2")
            .header("content-type", media_type)
            .body(Body::from("limit=7")).unwrap();
        let response = app.clone().oneshot(request).await.unwrap();
        let status = response.status();
        if status.is_success() {
            let text = axum::body::to_bytes(response.into_body(), 64).await.unwrap();
            println!("{label} {} {}", status.as_u16(), std::str::from_utf8(&text).unwrap());
        } else {
            println!("{label} {}", status.as_u16());
        }
    }
}
