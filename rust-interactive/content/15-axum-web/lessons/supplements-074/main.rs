use axum::{body::to_bytes, http::StatusCode, response::IntoResponse};

async fn show(label: &str, response: axum::response::Response) {
    let status = response.status().as_u16();
    let media = response.headers()["content-type"].to_str().unwrap().to_owned();
    let body = to_bytes(response.into_body(), 1024).await.unwrap();
    println!("{label}={status} {media} {}", String::from_utf8(body.to_vec()).unwrap());
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let title = "<b>draft & notes</b>";
    let escaped=title.replace('&',"&amp;").replace('<',"&lt;").replace('>',"&gt;");
    show("escaped",(StatusCode::OK,axum::response::Html(format!("<h1>{escaped}</h1>"))).into_response()).await;
    show("html", (StatusCode::OK, axum::response::Html(format!("<h1>{title}</h1>"))).into_response()).await;
    show("text", (StatusCode::OK, title).into_response()).await;
}
