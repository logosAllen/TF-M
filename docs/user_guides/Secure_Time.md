





<!DOCTYPE html>
<html lang="en">
  <head>
    <meta charset="utf-8">
  <link rel="dns-prefetch" href="https://assets-cdn.github.com">
  <link rel="dns-prefetch" href="https://avatars0.githubusercontent.com">
  <link rel="dns-prefetch" href="https://avatars1.githubusercontent.com">
  <link rel="dns-prefetch" href="https://avatars2.githubusercontent.com">
  <link rel="dns-prefetch" href="https://avatars3.githubusercontent.com">
  <link rel="dns-prefetch" href="https://github-cloud.s3.amazonaws.com">
  <link rel="dns-prefetch" href="https://user-images.githubusercontent.com/">



  <link crossorigin="anonymous" media="all" integrity="sha512-Z0JAar9+DkI1NjGVdZr3GivARUgJtA0o2eHlTv7Ou2gshR5awWVf8QGsq11Ns9ZxQLEs+G5/SuARmvpOLMzulw==" rel="stylesheet" href="https://assets-cdn.github.com/assets/frameworks-95aff0b550d3fe338b645a4deebdcb1b.css" />
  <link crossorigin="anonymous" media="all" integrity="sha512-lNzEgP1glNwLm7DSpg0503kMaKt4MtkJsukGwEbLU2DI5ENasHbS6CidDlrOUprY+k+P8TqO4qUvZ/R9dlw0uQ==" rel="stylesheet" href="https://assets-cdn.github.com/assets/github-485df5876e70d5017db11c0098fce0f7.css" />
  
  
  
  

  <meta name="viewport" content="width=device-width">
  
  <title>Mbed-PSA-Services-Docs/Secure_Time.md at master · ARMmbed/Mbed-PSA-Services-Docs</title>
    <meta name="description" content="Documentation for PSA secure time trusted functions - ARMmbed/Mbed-PSA-Services-Docs">
    <link rel="search" type="application/opensearchdescription+xml" href="/opensearch.xml" title="GitHub">
  <link rel="fluid-icon" href="https://github.com/fluidicon.png" title="GitHub">
  <meta property="fb:app_id" content="1401488693436528">

    
    <meta property="og:image" content="https://avatars0.githubusercontent.com/u/8916057?s=400&amp;v=4" /><meta property="og:site_name" content="GitHub" /><meta property="og:type" content="object" /><meta property="og:title" content="ARMmbed/Mbed-PSA-Services-Docs" /><meta property="og:url" content="https://github.com/ARMmbed/Mbed-PSA-Services-Docs" /><meta property="og:description" content="Documentation for PSA secure time trusted functions - ARMmbed/Mbed-PSA-Services-Docs" />

  <link rel="assets" href="https://assets-cdn.github.com/">
  <link rel="web-socket" href="wss://live.github.com/_sockets/VjI6MzA2MTM0MTA4OjhlYzM0NDExOGU2OWJhOTljNDQ2ZjFlOTE4YTFiMjJiODNmZTJlMTZkMThhMjFlNzhhMWZkNTRlZThhZTZiMTk=--1ff1ac59393d43ccad080e7747cf849273bb5860">
  <meta name="pjax-timeout" content="1000">
  <link rel="sudo-modal" href="/sessions/sudo_modal">
  <meta name="request-id" content="F1A5:0D19:4BE1F7:7EFC52:5B98D194" data-pjax-transient>


  

  <meta name="selected-link" value="repo_source" data-pjax-transient>

      <meta name="google-site-verification" content="KT5gs8h0wvaagLKAVWq8bbeNwnZZK1r1XQysX3xurLU">
    <meta name="google-site-verification" content="ZzhVyEFwb7w3e0-uOTltm8Jsck2F5StVihD0exw2fsA">
    <meta name="google-site-verification" content="GXs5KoUUkNCoaAZn7wPN-t01Pywp9M3sEjnt_3_ZWPc">

  <meta name="octolytics-host" content="collector.githubapp.com" /><meta name="octolytics-app-id" content="github" /><meta name="octolytics-event-url" content="https://collector.githubapp.com/github-external/browser_event" /><meta name="octolytics-dimension-request_id" content="F1A5:0D19:4BE1F7:7EFC52:5B98D194" /><meta name="octolytics-dimension-region_edge" content="iad" /><meta name="octolytics-dimension-region_render" content="iad" /><meta name="octolytics-actor-id" content="15226523" /><meta name="octolytics-actor-login" content="danny4478" /><meta name="octolytics-actor-hash" content="5536caaf1a4730eeb7bc3c00fd66251a5c18618c6e85cca62b71970f5674ec6f" />
<meta name="analytics-location" content="/&lt;user-name&gt;/&lt;repo-name&gt;/blob/show" data-pjax-transient="true" />



    <meta name="google-analytics" content="UA-3769691-2">

  <meta class="js-ga-set" name="userId" content="7381dec6b88d3c8def6ca63be9f5922f" %>

<meta class="js-ga-set" name="dimension1" content="Logged In">



  

      <meta name="hostname" content="github.com">
    <meta name="user-login" content="danny4478">

      <meta name="expected-hostname" content="github.com">
    <meta name="js-proxy-site-detection-payload" content="NDYwMjEwYjMwNThhZGRmYWEzNjE1ZDY4NzAxNGRkYTE1MjM2YTdhNjQ2YTRlNGEzMmVhZDA4Yjc4YzY1MjAyZnx7InJlbW90ZV9hZGRyZXNzIjoiMjE3LjE0MC4xMDYuMjkiLCJyZXF1ZXN0X2lkIjoiRjFBNTowRDE5OjRCRTFGNzo3RUZDNTI6NUI5OEQxOTQiLCJ0aW1lc3RhbXAiOjE1MzY3NDE3ODAsImhvc3QiOiJnaXRodWIuY29tIn0=">

    <meta name="enabled-features" content="DASHBOARD_V2_LAYOUT_OPT_IN,EXPLORE_DISCOVER_REPOSITORIES,UNIVERSE_BANNER,FREE_TRIALS,MARKETPLACE_INSIGHTS,MARKETPLACE_DOCKERFILE_CI_CTA,MARKETPLACE_PLAN_RESTRICTION_EDITOR,MARKETPLACE_SEARCH,MARKETPLACE_INSIGHTS_CONVERSION_PERCENTAGES,MARKETPLACE_RETARGETING,QUOTE_MARKDOWN">

  <meta name="html-safe-nonce" content="11dfa4ddf54b420a283e443e657a2314e14ae19e">

  <meta http-equiv="x-pjax-version" content="256ac2231ed34774f644b9d7f7522d8a">
  

      <link href="https://github.com/ARMmbed/Mbed-PSA-Services-Docs/commits/master.atom?token=AOhWmz1YKNvqF-ivKxXzr9w4R-L1l70cks65phIkwA%3D%3D" rel="alternate" title="Recent Commits to Mbed-PSA-Services-Docs:master" type="application/atom+xml">

  <meta name="go-import" content="github.com/ARMmbed/Mbed-PSA-Services-Docs git https://github.com/ARMmbed/Mbed-PSA-Services-Docs.git">

  <meta name="octolytics-dimension-user_id" content="8916057" /><meta name="octolytics-dimension-user_login" content="ARMmbed" /><meta name="octolytics-dimension-repository_id" content="124068418" /><meta name="octolytics-dimension-repository_nwo" content="ARMmbed/Mbed-PSA-Services-Docs" /><meta name="octolytics-dimension-repository_public" content="false" /><meta name="octolytics-dimension-repository_is_fork" content="false" /><meta name="octolytics-dimension-repository_network_root_id" content="124068418" /><meta name="octolytics-dimension-repository_network_root_nwo" content="ARMmbed/Mbed-PSA-Services-Docs" /><meta name="octolytics-dimension-repository_explore_github_marketplace_ci_cta_shown" content="false" />


    <link rel="canonical" href="https://github.com/ARMmbed/Mbed-PSA-Services-Docs/blob/master/secure-time/Secure_Time.md" data-pjax-transient>


  <meta name="browser-stats-url" content="https://api.github.com/_private/browser/stats">

  <meta name="browser-errors-url" content="https://api.github.com/_private/browser/errors">

  <link rel="mask-icon" href="https://assets-cdn.github.com/pinned-octocat.svg" color="#000000">
  <link rel="icon" type="image/x-icon" class="js-site-favicon" href="https://assets-cdn.github.com/favicon.ico">

<meta name="theme-color" content="#1e2327">


  <meta name="u2f-support" content="true">

  <link rel="manifest" href="/manifest.json" crossOrigin="use-credentials">

  </head>

  <body class="logged-in env-production page-blob">
    

  <div class="position-relative js-header-wrapper ">
    <a href="#start-of-content" tabindex="1" class="p-3 bg-blue text-white show-on-focus js-skip-to-content">Skip to content</a>
    <div id="js-pjax-loader-bar" class="pjax-loader-bar"><div class="progress"></div></div>

    
    
    



        
<header class="Header  f5" role="banner">
  <div class="d-flex flex-justify-between px-3 container-lg">
    <div class="d-flex flex-justify-between ">
      <div class="">
        <a class="header-logo-invertocat" href="https://github.com/" data-hotkey="g d" aria-label="Homepage" data-ga-click="Header, go to dashboard, icon:logo">
  <svg height="32" class="octicon octicon-mark-github" viewBox="0 0 16 16" version="1.1" width="32" aria-hidden="true"><path fill-rule="evenodd" d="M8 0C3.58 0 0 3.58 0 8c0 3.54 2.29 6.53 5.47 7.59.4.07.55-.17.55-.38 0-.19-.01-.82-.01-1.49-2.01.37-2.53-.49-2.69-.94-.09-.23-.48-.94-.82-1.13-.28-.15-.68-.52-.01-.53.63-.01 1.08.58 1.23.82.72 1.21 1.87.87 2.33.66.07-.52.28-.87.51-1.07-1.78-.2-3.64-.89-3.64-3.95 0-.87.31-1.59.82-2.15-.08-.2-.36-1.02.08-2.12 0 0 .67-.21 2.2.82.64-.18 1.32-.27 2-.27.68 0 1.36.09 2 .27 1.53-1.04 2.2-.82 2.2-.82.44 1.1.16 1.92.08 2.12.51.56.82 1.27.82 2.15 0 3.07-1.87 3.75-3.65 3.95.29.25.54.73.54 1.48 0 1.07-.01 1.93-.01 2.2 0 .21.15.46.55.38A8.013 8.013 0 0 0 16 8c0-4.42-3.58-8-8-8z"/></svg>
</a>

      </div>

    </div>

    <div class="HeaderMenu d-flex flex-justify-between flex-auto">
      <div class="d-flex">
            <div class="">
              <div class="header-search scoped-search site-scoped-search js-site-search position-relative js-jump-to"
  role="search combobox"
  aria-owns="jump-to-results"
  aria-label="Search or jump to"
  aria-haspopup="listbox"
  aria-expanded="true"
>
  <div class="position-relative">
    <!-- '"` --><!-- </textarea></xmp> --></option></form><form class="js-site-search-form" data-scope-type="Repository" data-scope-id="124068418" data-scoped-search-url="/ARMmbed/Mbed-PSA-Services-Docs/search" data-unscoped-search-url="/search" action="/ARMmbed/Mbed-PSA-Services-Docs/search" accept-charset="UTF-8" method="get"><input name="utf8" type="hidden" value="&#x2713;" />
      <label class="form-control header-search-wrapper header-search-wrapper-jump-to position-relative d-flex flex-justify-between flex-items-center js-chromeless-input-container">
        <input type="text"
          class="form-control header-search-input jump-to-field js-jump-to-field js-site-search-focus js-site-search-field is-clearable"
          data-hotkey="s,/"
          name="q"
          value=""
          placeholder="Search or jump to…"
          data-unscoped-placeholder="Search or jump to…"
          data-scoped-placeholder="Search or jump to…"
          autocapitalize="off"
          aria-autocomplete="list"
          aria-controls="jump-to-results"
          data-jump-to-suggestions-path="/_graphql/GetSuggestedNavigationDestinations#csrf-token=J9CdyUviTS9NwBKvfiPlojdD/DFTyJpbiZ4U2NbidfzbcvkjJTnClqwJg+4iDARILdQKZQ3a1ZfI7VtiurHVfw=="
          spellcheck="false"
          autocomplete="off"
          >
          <input type="hidden" class="js-site-search-type-field" name="type" >
            <img src="https://assets-cdn.github.com/images/search-shortcut-hint.svg" alt="" class="mr-2 header-search-key-slash">

            <div class="Box position-absolute overflow-hidden d-none jump-to-suggestions js-jump-to-suggestions-container">
              <ul class="d-none js-jump-to-suggestions-template-container">
                <li class="d-flex flex-justify-start flex-items-center p-0 f5 navigation-item js-navigation-item">
                  <a tabindex="-1" class="no-underline d-flex flex-auto flex-items-center p-2 jump-to-suggestions-path js-jump-to-suggestion-path js-navigation-open" href="">
                    <div class="jump-to-octicon js-jump-to-octicon mr-2 text-center d-none">
                      <svg height="16" width="16" class="octicon octicon-repo flex-shrink-0 js-jump-to-octicon-repo d-none" title="Repository" aria-label="Repository" viewBox="0 0 12 16" version="1.1" role="img"><path fill-rule="evenodd" d="M4 9H3V8h1v1zm0-3H3v1h1V6zm0-2H3v1h1V4zm0-2H3v1h1V2zm8-1v12c0 .55-.45 1-1 1H6v2l-1.5-1.5L3 16v-2H1c-.55 0-1-.45-1-1V1c0-.55.45-1 1-1h10c.55 0 1 .45 1 1zm-1 10H1v2h2v-1h3v1h5v-2zm0-10H2v9h9V1z"/></svg>
                      <svg height="16" width="16" class="octicon octicon-project flex-shrink-0 js-jump-to-octicon-project d-none" title="Project" aria-label="Project" viewBox="0 0 15 16" version="1.1" role="img"><path fill-rule="evenodd" d="M10 12h3V2h-3v10zm-4-2h3V2H6v8zm-4 4h3V2H2v12zm-1 1h13V1H1v14zM14 0H1a1 1 0 0 0-1 1v14a1 1 0 0 0 1 1h13a1 1 0 0 0 1-1V1a1 1 0 0 0-1-1z"/></svg>
                      <svg height="16" width="16" class="octicon octicon-search flex-shrink-0 js-jump-to-octicon-search d-none" title="Search" aria-label="Search" viewBox="0 0 16 16" version="1.1" role="img"><path fill-rule="evenodd" d="M15.7 13.3l-3.81-3.83A5.93 5.93 0 0 0 13 6c0-3.31-2.69-6-6-6S1 2.69 1 6s2.69 6 6 6c1.3 0 2.48-.41 3.47-1.11l3.83 3.81c.19.2.45.3.7.3.25 0 .52-.09.7-.3a.996.996 0 0 0 0-1.41v.01zM7 10.7c-2.59 0-4.7-2.11-4.7-4.7 0-2.59 2.11-4.7 4.7-4.7 2.59 0 4.7 2.11 4.7 4.7 0 2.59-2.11 4.7-4.7 4.7z"/></svg>
                    </div>

                    <img class="avatar mr-2 flex-shrink-0 js-jump-to-suggestion-avatar d-none" alt="" aria-label="Team" src="" width="28" height="28">

                    <div class="jump-to-suggestion-name js-jump-to-suggestion-name flex-auto overflow-hidden text-left no-wrap css-truncate css-truncate-target">
                    </div>

                    <div class="border rounded-1 flex-shrink-0 bg-gray px-1 text-gray-light ml-1 f6 d-none js-jump-to-badge-search">
                      <span class="js-jump-to-badge-search-text-default d-none" aria-label="in this repository">
                        In this repository
                      </span>
                      <span class="js-jump-to-badge-search-text-global d-none" aria-label="in all of GitHub">
                        All GitHub
                      </span>
                      <span aria-hidden="true" class="d-inline-block ml-1 v-align-middle">↵</span>
                    </div>

                    <div aria-hidden="true" class="border rounded-1 flex-shrink-0 bg-gray px-1 text-gray-light ml-1 f6 d-none d-on-nav-focus js-jump-to-badge-jump">
                      Jump to
                      <span class="d-inline-block ml-1 v-align-middle">↵</span>
                    </div>
                  </a>
                </li>
              </ul>
              <ul class="d-none js-jump-to-no-results-template-container">
                <li class="d-flex flex-justify-center flex-items-center p-3 f5 d-none">
                  <span class="text-gray">No suggested jump to results</span>
                </li>
              </ul>

              <ul id="jump-to-results" class="js-navigation-container jump-to-suggestions-results-container js-jump-to-suggestions-results-container" >
                <li class="d-flex flex-justify-center flex-items-center p-0 f5">
                  <img src="https://assets-cdn.github.com/images/spinners/octocat-spinner-128.gif" alt="Octocat Spinner Icon" class="m-2" width="28">
                </li>
              </ul>
            </div>
      </label>
</form>  </div>
</div>

            </div>

          <ul class="d-flex pl-2 flex-items-center text-bold list-style-none" role="navigation">
            <li>
              <a class="js-selected-navigation-item HeaderNavlink px-2" data-hotkey="g p" data-ga-click="Header, click, Nav menu - item:pulls context:user" aria-label="Pull requests you created" data-selected-links="/pulls /pulls/assigned /pulls/mentioned /pulls" href="/pulls">
                Pull requests
</a>            </li>
            <li>
              <a class="js-selected-navigation-item HeaderNavlink px-2" data-hotkey="g i" data-ga-click="Header, click, Nav menu - item:issues context:user" aria-label="Issues you created" data-selected-links="/issues /issues/assigned /issues/mentioned /issues" href="/issues">
                Issues
</a>            </li>
              <li>
                <a class="js-selected-navigation-item HeaderNavlink px-2" data-ga-click="Header, click, Nav menu - item:marketplace context:user" data-octo-click="marketplace_click" data-octo-dimensions="location:nav_bar" data-selected-links=" /marketplace" href="/marketplace">
                   Marketplace
</a>              </li>
            <li>
              <a class="js-selected-navigation-item HeaderNavlink px-2" data-ga-click="Header, click, Nav menu - item:explore" data-selected-links="/explore /trending /trending/developers /integrations /integrations/feature/code /integrations/feature/collaborate /integrations/feature/ship showcases showcases_search showcases_landing /explore" href="/explore">
                Explore
</a>            </li>
          </ul>
      </div>

      <div class="d-flex">
        
<ul class="user-nav d-flex flex-items-center list-style-none" id="user-links">
  <li class="dropdown">
    <span class="d-inline-block  px-2">
      
    <a aria-label="You have unread notifications" class="notification-indicator tooltipped tooltipped-s  js-socket-channel js-notification-indicator" data-hotkey="g n" data-ga-click="Header, go to notifications, icon:unread" data-channel="notification-changed:15226523" href="/notifications">
        <span class="mail-status unread"></span>
        <svg class="octicon octicon-bell" viewBox="0 0 14 16" version="1.1" width="14" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M13.99 11.991v1H0v-1l.73-.58c.769-.769.809-2.547 1.189-4.416.77-3.767 4.077-4.996 4.077-4.996 0-.55.45-1 .999-1 .55 0 1 .45 1 1 0 0 3.387 1.229 4.156 4.996.38 1.879.42 3.657 1.19 4.417l.659.58h-.01zM6.995 15.99c1.11 0 1.999-.89 1.999-1.999H4.996c0 1.11.89 1.999 1.999 1.999z"/></svg>
</a>
    </span>
  </li>

  <li class="dropdown">
    <details class="details-overlay details-reset d-flex px-2 flex-items-center">
      <summary class="HeaderNavlink"
         aria-label="Create new…"
         data-ga-click="Header, create new, icon:add">
        <svg class="octicon octicon-plus float-left mr-1 mt-1" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 9H7v5H5V9H0V7h5V2h2v5h5v2z"/></svg>
        <span class="dropdown-caret mt-1"></span>
      </summary>
      <details-menu class="dropdown-menu dropdown-menu-sw">
        
<a role="menuitem" class="dropdown-item" href="/new" data-ga-click="Header, create new repository">
  New repository
</a>

  <a role="menuitem" class="dropdown-item" href="/new/import" data-ga-click="Header, import a repository">
    Import repository
  </a>

<a role="menuitem" class="dropdown-item" href="https://gist.github.com/" data-ga-click="Header, create new gist">
  New gist
</a>

  <a role="menuitem" class="dropdown-item" href="/organizations/new" data-ga-click="Header, create new organization">
    New organization
  </a>


  <div class="dropdown-divider"></div>
  <div class="dropdown-header">
    <span title="ARMmbed/Mbed-PSA-Services-Docs">This repository</span>
  </div>
    <a role="menuitem" class="dropdown-item" href="/ARMmbed/Mbed-PSA-Services-Docs/issues/new" data-ga-click="Header, create new issue">
      New issue
    </a>

      </details-menu>
    </details>
  </li>

  <li class="dropdown">

    <details class="details-overlay details-reset d-flex pl-2 flex-items-center">
      <summary class="HeaderNavlink name mt-1"
        aria-label="View profile and more"
        data-ga-click="Header, show menu, icon:avatar">
        <img alt="@danny4478" class="avatar float-left mr-1" src="https://avatars3.githubusercontent.com/u/15226523?s=40&amp;v=4" height="20" width="20">
        <span class="dropdown-caret"></span>
      </summary>
      <details-menu class="dropdown-menu dropdown-menu-sw">
        <ul>
          <li class="header-nav-current-user css-truncate"><a role="menuitem" class="no-underline user-profile-link px-3 pt-2 pb-2 mb-n2 mt-n1 d-block" href="/danny4478" data-ga-click="Header, go to profile, text:Signed in as">Signed in as <strong class="css-truncate-target">danny4478</strong></a></li>
          <li class="dropdown-divider"></li>
          <li><a role="menuitem" class="dropdown-item" href="/danny4478" data-ga-click="Header, go to profile, text:your profile">Your profile</a></li>
          <li><a role="menuitem" class="dropdown-item" href="/danny4478?tab=repositories" data-ga-click="Header, go to repositories, text:your repositories">Your repositories</a></li>
          <li><a role="menuitem" class="dropdown-item" href="/danny4478?tab=stars" data-ga-click="Header, go to starred repos, text:your stars">Your stars</a></li>
            <li><a role="menuitem" class="dropdown-item" href="https://gist.github.com/" data-ga-click="Header, your gists, text:your gists">Your gists</a></li>
          <li class="dropdown-divider"></li>
          <li><a role="menuitem" class="dropdown-item" href="https://help.github.com" data-ga-click="Header, go to help, text:help">Help</a></li>
          <li><a role="menuitem" class="dropdown-item" href="/settings/profile" data-ga-click="Header, go to settings, icon:settings">Settings</a></li>
          <li>
            <!-- '"` --><!-- </textarea></xmp> --></option></form><form class="logout-form" action="/logout" accept-charset="UTF-8" method="post"><input name="utf8" type="hidden" value="&#x2713;" /><input type="hidden" name="authenticity_token" value="JNMdS3xEaWNnQTUsgw+UkjZQ7XDM9dGYfPMwTDK3uYa4OfRyOw0+QuDgMnD4eFa3+oBAx/C4x3ufdDvtguCzFQ==" />
              <button type="submit" class="dropdown-item dropdown-signout" data-ga-click="Header, sign out, icon:logout" role="menuitem">
                Sign out
              </button>
</form>          </li>
        </ul>
      </details-menu>
    </details>
  </li>
</ul>



        <!-- '"` --><!-- </textarea></xmp> --></option></form><form class="sr-only right-0" action="/logout" accept-charset="UTF-8" method="post"><input name="utf8" type="hidden" value="&#x2713;" /><input type="hidden" name="authenticity_token" value="rCSdZ0CY9CocajzV14rYjRtkoob8CgKCE3zI2sCVk6YwznReB9GjC5vLO4ms/Rqo17QPMcBHFGHw+8N7cMKZNQ==" />
          <button type="submit" class="dropdown-item dropdown-signout" data-ga-click="Header, sign out, icon:logout">
            Sign out
          </button>
</form>      </div>
    </div>
  </div>
</header>

      

  </div>

  <div id="start-of-content" class="show-on-focus"></div>

    <div id="js-flash-container">


</div>



  <div role="main" class="application-main ">
        <div itemscope itemtype="http://schema.org/SoftwareSourceCode" class="">
    <div id="js-repo-pjax-container" data-pjax-container >
      





  



  <div class="pagehead repohead instapaper_ignore readability-menu experiment-repo-nav  ">
    <div class="repohead-details-container clearfix container">

      <ul class="pagehead-actions">
  <li>
        <!-- '"` --><!-- </textarea></xmp> --></option></form><form data-autosubmit="true" data-remote="true" class="js-social-container" action="/notifications/subscribe" accept-charset="UTF-8" method="post"><input name="utf8" type="hidden" value="&#x2713;" /><input type="hidden" name="authenticity_token" value="8cYMzcCcMzWoDF0jX0y4IZcEhEq77xZ6nmVfqBryY8+VuZWnOqJMEC3Q6zZ5QGo9icWeYS15u5nWZruXdV09qw==" />      <input type="hidden" name="repository_id" id="repository_id" value="124068418" class="form-control" />

        <div class="select-menu js-menu-container js-select-menu">
          <a href="/ARMmbed/Mbed-PSA-Services-Docs/subscription"
            class="btn btn-sm btn-with-count select-menu-button js-menu-target"
            role="button"
            aria-haspopup="true"
            aria-expanded="false"
            aria-label="Toggle repository notifications menu"
            data-ga-click="Repository, click Watch settings, action:blob#show">
            <span class="js-select-button">
                <svg class="octicon octicon-eye v-align-text-bottom" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M8.06 2C3 2 0 8 0 8s3 6 8.06 6C13 14 16 8 16 8s-3-6-7.94-6zM8 12c-2.2 0-4-1.78-4-4 0-2.2 1.8-4 4-4 2.22 0 4 1.8 4 4 0 2.22-1.78 4-4 4zm2-4c0 1.11-.89 2-2 2-1.11 0-2-.89-2-2 0-1.11.89-2 2-2 1.11 0 2 .89 2 2z"/></svg>
                Watch
            </span>
          </a>
          <a class="social-count js-social-count"
            href="/ARMmbed/Mbed-PSA-Services-Docs/watchers"
            aria-label="15 users are watching this repository">
            15
          </a>

        <div class="select-menu-modal-holder">
          <div class="select-menu-modal subscription-menu-modal js-menu-content">
            <div class="select-menu-header js-navigation-enable" tabindex="-1">
              <svg class="octicon octicon-x js-menu-close" role="img" aria-label="Close" viewBox="0 0 12 16" version="1.1" width="12" height="16"><path fill-rule="evenodd" d="M7.48 8l3.75 3.75-1.48 1.48L6 9.48l-3.75 3.75-1.48-1.48L4.52 8 .77 4.25l1.48-1.48L6 6.52l3.75-3.75 1.48 1.48L7.48 8z"/></svg>
              <span class="select-menu-title">Notifications</span>
            </div>

              <div class="select-menu-list js-navigation-container" role="menu">

                <div class="select-menu-item js-navigation-item selected" role="menuitem" tabindex="0">
                  <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
                  <div class="select-menu-item-text">
                    <input type="radio" name="do" id="do_included" value="included" checked="checked" />
                    <span class="select-menu-item-heading">Not watching</span>
                    <span class="description">Be notified when participating or @mentioned.</span>
                    <span class="js-select-button-text hidden-select-button-text">
                      <svg class="octicon octicon-eye v-align-text-bottom" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M8.06 2C3 2 0 8 0 8s3 6 8.06 6C13 14 16 8 16 8s-3-6-7.94-6zM8 12c-2.2 0-4-1.78-4-4 0-2.2 1.8-4 4-4 2.22 0 4 1.8 4 4 0 2.22-1.78 4-4 4zm2-4c0 1.11-.89 2-2 2-1.11 0-2-.89-2-2 0-1.11.89-2 2-2 1.11 0 2 .89 2 2z"/></svg>
                      Watch
                    </span>
                  </div>
                </div>

                <div class="select-menu-item js-navigation-item " role="menuitem" tabindex="0">
                  <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
                  <div class="select-menu-item-text">
                    <input type="radio" name="do" id="do_subscribed" value="subscribed" />
                    <span class="select-menu-item-heading">Watching</span>
                    <span class="description">Be notified of all conversations.</span>
                    <span class="js-select-button-text hidden-select-button-text">
                      <svg class="octicon octicon-eye v-align-text-bottom" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M8.06 2C3 2 0 8 0 8s3 6 8.06 6C13 14 16 8 16 8s-3-6-7.94-6zM8 12c-2.2 0-4-1.78-4-4 0-2.2 1.8-4 4-4 2.22 0 4 1.8 4 4 0 2.22-1.78 4-4 4zm2-4c0 1.11-.89 2-2 2-1.11 0-2-.89-2-2 0-1.11.89-2 2-2 1.11 0 2 .89 2 2z"/></svg>
                        Unwatch
                    </span>
                  </div>
                </div>

                <div class="select-menu-item js-navigation-item " role="menuitem" tabindex="0">
                  <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
                  <div class="select-menu-item-text">
                    <input type="radio" name="do" id="do_ignore" value="ignore" />
                    <span class="select-menu-item-heading">Ignoring</span>
                    <span class="description">Never be notified.</span>
                    <span class="js-select-button-text hidden-select-button-text">
                      <svg class="octicon octicon-mute v-align-text-bottom" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M8 2.81v10.38c0 .67-.81 1-1.28.53L3 10H1c-.55 0-1-.45-1-1V7c0-.55.45-1 1-1h2l3.72-3.72C7.19 1.81 8 2.14 8 2.81zm7.53 3.22l-1.06-1.06-1.97 1.97-1.97-1.97-1.06 1.06L11.44 8 9.47 9.97l1.06 1.06 1.97-1.97 1.97 1.97 1.06-1.06L13.56 8l1.97-1.97z"/></svg>
                        Stop ignoring
                    </span>
                  </div>
                </div>

              </div>

            </div>
          </div>
        </div>
</form>
  </li>

  <li>
    
  <div class="js-toggler-container js-social-container starring-container ">
    <!-- '"` --><!-- </textarea></xmp> --></option></form><form class="starred js-social-form" action="/ARMmbed/Mbed-PSA-Services-Docs/unstar" accept-charset="UTF-8" method="post"><input name="utf8" type="hidden" value="&#x2713;" /><input type="hidden" name="authenticity_token" value="7OsJsurcCaXsdyEX6iNOiKCdUzBEu1wAgqxQejlqTgMR3zJ5hsvwogaLRiu05RBjZw/fuUXuEbFnIEt3RsBU0A==" />
      <input type="hidden" name="context" value="repository"></input>
      <button
        type="submit"
        class="btn btn-sm btn-with-count js-toggler-target"
        aria-label="Unstar this repository" title="Unstar ARMmbed/Mbed-PSA-Services-Docs"
        data-ga-click="Repository, click unstar button, action:blob#show; text:Unstar">
        <svg class="octicon octicon-star v-align-text-bottom" viewBox="0 0 14 16" version="1.1" width="14" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M14 6l-4.9-.64L7 1 4.9 5.36 0 6l3.6 3.26L2.67 14 7 11.67 11.33 14l-.93-4.74L14 6z"/></svg>
        Unstar
      </button>
        <a class="social-count js-social-count" href="/ARMmbed/Mbed-PSA-Services-Docs/stargazers"
           aria-label="3 users starred this repository">
          3
        </a>
</form>
    <!-- '"` --><!-- </textarea></xmp> --></option></form><form class="unstarred js-social-form" action="/ARMmbed/Mbed-PSA-Services-Docs/star" accept-charset="UTF-8" method="post"><input name="utf8" type="hidden" value="&#x2713;" /><input type="hidden" name="authenticity_token" value="D0pLRc0Q/XL8+DDsBxAAigKytYIBGBiGuNqYaydiV0/7HES/tMX6x5Xj55WkFj3VkLBSJqKYgmitXGWZ3oT26g==" />
      <input type="hidden" name="context" value="repository"></input>
      <button
        type="submit"
        class="btn btn-sm btn-with-count js-toggler-target"
        aria-label="Star this repository" title="Star ARMmbed/Mbed-PSA-Services-Docs"
        data-ga-click="Repository, click star button, action:blob#show; text:Star">
        <svg class="octicon octicon-star v-align-text-bottom" viewBox="0 0 14 16" version="1.1" width="14" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M14 6l-4.9-.64L7 1 4.9 5.36 0 6l3.6 3.26L2.67 14 7 11.67 11.33 14l-.93-4.74L14 6z"/></svg>
        Star
      </button>
        <a class="social-count js-social-count" href="/ARMmbed/Mbed-PSA-Services-Docs/stargazers"
           aria-label="3 users starred this repository">
          3
        </a>
</form>  </div>

  </li>

  <li>
          <details class="details-reset details-overlay details-overlay-dark d-inline-block float-left"
            data-deferred-details-content-url="/ARMmbed/Mbed-PSA-Services-Docs/fork?fragment=1">
            <summary class="btn btn-sm btn-with-count"
              title="Fork your own copy of ARMmbed/Mbed-PSA-Services-Docs to your account"
              data-ga-click="Repository, show fork modal, action:blob#show; text:Fork">
              <svg class="octicon octicon-repo-forked v-align-text-bottom" viewBox="0 0 10 16" version="1.1" width="10" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M8 1a1.993 1.993 0 0 0-1 3.72V6L5 8 3 6V4.72A1.993 1.993 0 0 0 2 1a1.993 1.993 0 0 0-1 3.72V6.5l3 3v1.78A1.993 1.993 0 0 0 5 15a1.993 1.993 0 0 0 1-3.72V9.5l3-3V4.72A1.993 1.993 0 0 0 8 1zM2 4.2C1.34 4.2.8 3.65.8 3c0-.65.55-1.2 1.2-1.2.65 0 1.2.55 1.2 1.2 0 .65-.55 1.2-1.2 1.2zm3 10c-.66 0-1.2-.55-1.2-1.2 0-.65.55-1.2 1.2-1.2.65 0 1.2.55 1.2 1.2 0 .65-.55 1.2-1.2 1.2zm3-10c-.66 0-1.2-.55-1.2-1.2 0-.65.55-1.2 1.2-1.2.65 0 1.2.55 1.2 1.2 0 .65-.55 1.2-1.2 1.2z"/></svg>
              Fork
            </summary>
            <details-dialog class="anim-fade-in fast Box Box--overlay d-flex flex-column">
              <div class="Box-header">
                <button class="Box-btn-octicon btn-octicon float-right" type="button" aria-label="Close dialog" data-close-dialog>
                  <svg class="octicon octicon-x" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M7.48 8l3.75 3.75-1.48 1.48L6 9.48l-3.75 3.75-1.48-1.48L4.52 8 .77 4.25l1.48-1.48L6 6.52l3.75-3.75 1.48 1.48L7.48 8z"/></svg>
                </button>
                <h3 class="Box-title">Where should we fork this repository?</h3>
              </div>
              <div class="Box-body overflow-auto text-center">
                <include-fragment>
                  <div class="octocat-spinner my-3" aria-label="Loading..."></div>
                  <p class="f5 text-gray">If this dialog fails to load, you can visit <a href="/ARMmbed/Mbed-PSA-Services-Docs/fork">the fork page</a> directly.</p>
                </include-fragment>
              </div>
            </details-dialog>
          </details>

    <a href="/ARMmbed/Mbed-PSA-Services-Docs/network/members" class="social-count"
       aria-label="3 users forked this repository">
      3
    </a>
  </li>
</ul>

      <h1 class="private ">
  <svg class="octicon octicon-lock" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 13H3v-1h1v1zm8-6v7c0 .55-.45 1-1 1H1c-.55 0-1-.45-1-1V7c0-.55.45-1 1-1h1V4c0-2.2 1.8-4 4-4s4 1.8 4 4v2h1c.55 0 1 .45 1 1zM3.8 6h4.41V4c0-1.22-.98-2.2-2.2-2.2-1.22 0-2.2.98-2.2 2.2v2H3.8zM11 7H2v7h9V7zM4 8H3v1h1V8zm0 2H3v1h1v-1z"/></svg>
  <span class="author" itemprop="author"><a class="url fn" rel="author" href="/ARMmbed">ARMmbed</a></span><!--
--><span class="path-divider">/</span><!--
--><strong itemprop="name"><a data-pjax="#js-repo-pjax-container" href="/ARMmbed/Mbed-PSA-Services-Docs">Mbed-PSA-Services-Docs</a></strong>
    <span class="Label Label--outline v-align-middle">Private</span>

</h1>

    </div>
    
<nav class="reponav js-repo-nav js-sidenav-container-pjax container"
     itemscope
     itemtype="http://schema.org/BreadcrumbList"
     role="navigation"
     data-pjax="#js-repo-pjax-container">

  <span itemscope itemtype="http://schema.org/ListItem" itemprop="itemListElement">
    <a class="js-selected-navigation-item selected reponav-item" itemprop="url" data-hotkey="g c" data-selected-links="repo_source repo_downloads repo_commits repo_releases repo_tags repo_branches repo_packages /ARMmbed/Mbed-PSA-Services-Docs" href="/ARMmbed/Mbed-PSA-Services-Docs">
      <svg class="octicon octicon-code" viewBox="0 0 14 16" version="1.1" width="14" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M9.5 3L8 4.5 11.5 8 8 11.5 9.5 13 14 8 9.5 3zm-5 0L0 8l4.5 5L6 11.5 2.5 8 6 4.5 4.5 3z"/></svg>
      <span itemprop="name">Code</span>
      <meta itemprop="position" content="1">
</a>  </span>

    <span itemscope itemtype="http://schema.org/ListItem" itemprop="itemListElement">
      <a itemprop="url" data-hotkey="g i" class="js-selected-navigation-item reponav-item" data-selected-links="repo_issues repo_labels repo_milestones /ARMmbed/Mbed-PSA-Services-Docs/issues" href="/ARMmbed/Mbed-PSA-Services-Docs/issues">
        <svg class="octicon octicon-issue-opened" viewBox="0 0 14 16" version="1.1" width="14" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M7 2.3c3.14 0 5.7 2.56 5.7 5.7s-2.56 5.7-5.7 5.7A5.71 5.71 0 0 1 1.3 8c0-3.14 2.56-5.7 5.7-5.7zM7 1C3.14 1 0 4.14 0 8s3.14 7 7 7 7-3.14 7-7-3.14-7-7-7zm1 3H6v5h2V4zm0 6H6v2h2v-2z"/></svg>
        <span itemprop="name">Issues</span>
        <span class="Counter">13</span>
        <meta itemprop="position" content="2">
</a>    </span>

  <span itemscope itemtype="http://schema.org/ListItem" itemprop="itemListElement">
    <a data-hotkey="g p" itemprop="url" class="js-selected-navigation-item reponav-item" data-selected-links="repo_pulls checks /ARMmbed/Mbed-PSA-Services-Docs/pulls" href="/ARMmbed/Mbed-PSA-Services-Docs/pulls">
      <svg class="octicon octicon-git-pull-request" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M11 11.28V5c-.03-.78-.34-1.47-.94-2.06C9.46 2.35 8.78 2.03 8 2H7V0L4 3l3 3V4h1c.27.02.48.11.69.31.21.2.3.42.31.69v6.28A1.993 1.993 0 0 0 10 15a1.993 1.993 0 0 0 1-3.72zm-1 2.92c-.66 0-1.2-.55-1.2-1.2 0-.65.55-1.2 1.2-1.2.65 0 1.2.55 1.2 1.2 0 .65-.55 1.2-1.2 1.2zM4 3c0-1.11-.89-2-2-2a1.993 1.993 0 0 0-1 3.72v6.56A1.993 1.993 0 0 0 2 15a1.993 1.993 0 0 0 1-3.72V4.72c.59-.34 1-.98 1-1.72zm-.8 10c0 .66-.55 1.2-1.2 1.2-.65 0-1.2-.55-1.2-1.2 0-.65.55-1.2 1.2-1.2.65 0 1.2.55 1.2 1.2zM2 4.2C1.34 4.2.8 3.65.8 3c0-.65.55-1.2 1.2-1.2.65 0 1.2.55 1.2 1.2 0 .65-.55 1.2-1.2 1.2z"/></svg>
      <span itemprop="name">Pull requests</span>
      <span class="Counter">1</span>
      <meta itemprop="position" content="3">
</a>  </span>

    <a data-hotkey="g b" class="js-selected-navigation-item reponav-item" data-selected-links="repo_projects new_repo_project repo_project /ARMmbed/Mbed-PSA-Services-Docs/projects" href="/ARMmbed/Mbed-PSA-Services-Docs/projects">
      <svg class="octicon octicon-project" viewBox="0 0 15 16" version="1.1" width="15" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M10 12h3V2h-3v10zm-4-2h3V2H6v8zm-4 4h3V2H2v12zm-1 1h13V1H1v14zM14 0H1a1 1 0 0 0-1 1v14a1 1 0 0 0 1 1h13a1 1 0 0 0 1-1V1a1 1 0 0 0-1-1z"/></svg>
      Projects
      <span class="Counter" >0</span>
</a>

    <a class="js-selected-navigation-item reponav-item" data-hotkey="g w" data-selected-links="repo_wiki /ARMmbed/Mbed-PSA-Services-Docs/wiki" href="/ARMmbed/Mbed-PSA-Services-Docs/wiki">
      <svg class="octicon octicon-book" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M3 5h4v1H3V5zm0 3h4V7H3v1zm0 2h4V9H3v1zm11-5h-4v1h4V5zm0 2h-4v1h4V7zm0 2h-4v1h4V9zm2-6v9c0 .55-.45 1-1 1H9.5l-1 1-1-1H2c-.55 0-1-.45-1-1V3c0-.55.45-1 1-1h5.5l1 1 1-1H15c.55 0 1 .45 1 1zm-8 .5L7.5 3H2v9h6V3.5zm7-.5H9.5l-.5.5V12h6V3z"/></svg>
      Wiki
</a>

  <a class="js-selected-navigation-item reponav-item" data-selected-links="repo_graphs repo_contributors dependency_graph pulse /ARMmbed/Mbed-PSA-Services-Docs/pulse" href="/ARMmbed/Mbed-PSA-Services-Docs/pulse">
    <svg class="octicon octicon-graph" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M16 14v1H0V0h1v14h15zM5 13H3V8h2v5zm4 0H7V3h2v10zm4 0h-2V6h2v7z"/></svg>
    Insights
</a>

</nav>


  </div>

<div class="container new-discussion-timeline experiment-repo-nav  ">
  <div class="repository-content ">

    
  <a class="d-none js-permalink-shortcut" data-hotkey="y" href="/ARMmbed/Mbed-PSA-Services-Docs/blob/afb03d4d74ac947a9f144cdecb2ee5165f2a3d45/secure-time/Secure_Time.md">Permalink</a>

  <!-- blob contrib key: blob_contributors:v21:2f56a695bbd1676079a05d391e7d0cf6 -->

  

  <div class="file-navigation">
    
<div class="select-menu branch-select-menu js-menu-container js-select-menu float-left">
  <button class=" btn btn-sm select-menu-button js-menu-target css-truncate" data-hotkey="w"
    
    type="button" aria-label="Switch branches or tags" aria-expanded="false" aria-haspopup="true">
      <i>Branch:</i>
      <span class="js-select-button css-truncate-target">master</span>
  </button>

  <div class="select-menu-modal-holder js-menu-content js-navigation-container" data-pjax>

    <div class="select-menu-modal">
      <div class="select-menu-header">
        <svg class="octicon octicon-x js-menu-close" role="img" aria-label="Close" viewBox="0 0 12 16" version="1.1" width="12" height="16"><path fill-rule="evenodd" d="M7.48 8l3.75 3.75-1.48 1.48L6 9.48l-3.75 3.75-1.48-1.48L4.52 8 .77 4.25l1.48-1.48L6 6.52l3.75-3.75 1.48 1.48L7.48 8z"/></svg>
        <span class="select-menu-title">Switch branches/tags</span>
      </div>

      <div class="select-menu-filters">
        <div class="select-menu-text-filter">
          <input type="text" aria-label="Find or create a branch…" id="context-commitish-filter-field" class="form-control js-filterable-field js-navigation-enable" placeholder="Find or create a branch…">
        </div>
        <div class="select-menu-tabs">
          <ul>
            <li class="select-menu-tab">
              <a href="#" data-tab-filter="branches" data-filter-placeholder="Find or create a branch…" class="js-select-menu-tab" role="tab">Branches</a>
            </li>
            <li class="select-menu-tab">
              <a href="#" data-tab-filter="tags" data-filter-placeholder="Find a tag…" class="js-select-menu-tab" role="tab">Tags</a>
            </li>
          </ul>
        </div>
      </div>

      <div class="select-menu-list select-menu-tab-bucket js-select-menu-tab-bucket" data-tab-filter="branches" role="menu">

        <div data-filterable-for="context-commitish-filter-field" data-filterable-type="substring">


            <a class="select-menu-item js-navigation-item js-navigation-open "
               href="/ARMmbed/Mbed-PSA-Services-Docs/blob/alzix-patch-1/secure-time/Secure_Time.md"
               data-name="alzix-patch-1"
               data-skip-pjax="true"
               rel="nofollow">
              <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
              <span class="select-menu-item-text css-truncate-target js-select-menu-filter-text">
                alzix-patch-1
              </span>
            </a>
            <a class="select-menu-item js-navigation-item js-navigation-open "
               href="/ARMmbed/Mbed-PSA-Services-Docs/blob/alzix-patch-2/secure-time/Secure_Time.md"
               data-name="alzix-patch-2"
               data-skip-pjax="true"
               rel="nofollow">
              <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
              <span class="select-menu-item-text css-truncate-target js-select-menu-filter-text">
                alzix-patch-2
              </span>
            </a>
            <a class="select-menu-item js-navigation-item js-navigation-open "
               href="/ARMmbed/Mbed-PSA-Services-Docs/blob/alzix-patch-N/secure-time/Secure_Time.md"
               data-name="alzix-patch-N"
               data-skip-pjax="true"
               rel="nofollow">
              <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
              <span class="select-menu-item-text css-truncate-target js-select-menu-filter-text">
                alzix-patch-N
              </span>
            </a>
            <a class="select-menu-item js-navigation-item js-navigation-open "
               href="/ARMmbed/Mbed-PSA-Services-Docs/blob/audit_logs_design_doc/secure-time/Secure_Time.md"
               data-name="audit_logs_design_doc"
               data-skip-pjax="true"
               rel="nofollow">
              <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
              <span class="select-menu-item-text css-truncate-target js-select-menu-filter-text">
                audit_logs_design_doc
              </span>
            </a>
            <a class="select-menu-item js-navigation-item js-navigation-open selected"
               href="/ARMmbed/Mbed-PSA-Services-Docs/blob/master/secure-time/Secure_Time.md"
               data-name="master"
               data-skip-pjax="true"
               rel="nofollow">
              <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
              <span class="select-menu-item-text css-truncate-target js-select-menu-filter-text">
                master
              </span>
            </a>
            <a class="select-menu-item js-navigation-item js-navigation-open "
               href="/ARMmbed/Mbed-PSA-Services-Docs/blob/time-blob-v2/secure-time/Secure_Time.md"
               data-name="time-blob-v2"
               data-skip-pjax="true"
               rel="nofollow">
              <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
              <span class="select-menu-item-text css-truncate-target js-select-menu-filter-text">
                time-blob-v2
              </span>
            </a>
            <a class="select-menu-item js-navigation-item js-navigation-open "
               href="/ARMmbed/Mbed-PSA-Services-Docs/blob/updates/secure-time/Secure_Time.md"
               data-name="updates"
               data-skip-pjax="true"
               rel="nofollow">
              <svg class="octicon octicon-check select-menu-item-icon" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M12 5l-8 8-4-4 1.5-1.5L4 10l6.5-6.5L12 5z"/></svg>
              <span class="select-menu-item-text css-truncate-target js-select-menu-filter-text">
                updates
              </span>
            </a>
        </div>

          <!-- '"` --><!-- </textarea></xmp> --></option></form><form class="select-menu-new-item-form js-new-item-form" action="/ARMmbed/Mbed-PSA-Services-Docs/branches" accept-charset="UTF-8" method="post"><input name="utf8" type="hidden" value="&#x2713;" /><input type="hidden" name="authenticity_token" value="mdHDA1bPzaADuJRb9TjaK2Ew3s94Lu/YK2/Cc76JgUA4yOiidTiFbeOB6HHhiHO4/FFSbm0tODQkRxSonbtHqA==" />
            <input type="hidden" name="name" id="name" class="js-new-item-value">
            <input type="hidden" name="branch" id="branch" value="master">
            <input type="hidden" name="path" id="path" value="secure-time/Secure_Time.md">

            <button type="submit" class="width-full select-menu-item js-navigation-open js-navigation-item">
              <svg class="octicon octicon-git-branch select-menu-item-icon" viewBox="0 0 10 16" version="1.1" width="10" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M10 5c0-1.11-.89-2-2-2a1.993 1.993 0 0 0-1 3.72v.3c-.02.52-.23.98-.63 1.38-.4.4-.86.61-1.38.63-.83.02-1.48.16-2 .45V4.72a1.993 1.993 0 0 0-1-3.72C.88 1 0 1.89 0 3a2 2 0 0 0 1 1.72v6.56c-.59.35-1 .99-1 1.72 0 1.11.89 2 2 2 1.11 0 2-.89 2-2 0-.53-.2-1-.53-1.36.09-.06.48-.41.59-.47.25-.11.56-.17.94-.17 1.05-.05 1.95-.45 2.75-1.25S8.95 7.77 9 6.73h-.02C9.59 6.37 10 5.73 10 5zM2 1.8c.66 0 1.2.55 1.2 1.2 0 .65-.55 1.2-1.2 1.2C1.35 4.2.8 3.65.8 3c0-.65.55-1.2 1.2-1.2zm0 12.41c-.66 0-1.2-.55-1.2-1.2 0-.65.55-1.2 1.2-1.2.65 0 1.2.55 1.2 1.2 0 .65-.55 1.2-1.2 1.2zm6-8c-.66 0-1.2-.55-1.2-1.2 0-.65.55-1.2 1.2-1.2.65 0 1.2.55 1.2 1.2 0 .65-.55 1.2-1.2 1.2z"/></svg>
              <div class="select-menu-item-text">
                <span class="select-menu-item-heading">Create branch: <span class="js-new-item-name"></span></span>
                <span class="description">from ‘master’</span>
              </div>
            </button>
</form>
      </div>

      <div class="select-menu-list select-menu-tab-bucket js-select-menu-tab-bucket" data-tab-filter="tags">
        <div data-filterable-for="context-commitish-filter-field" data-filterable-type="substring">


        </div>

        <div class="select-menu-no-results">Nothing to show</div>
      </div>

    </div>
  </div>
</div>

    <div class="BtnGroup float-right">
      <a href="/ARMmbed/Mbed-PSA-Services-Docs/find/master"
            class="js-pjax-capture-input btn btn-sm BtnGroup-item"
            data-pjax
            data-hotkey="t">
        Find file
      </a>
      <clipboard-copy for="blob-path" class="btn btn-sm BtnGroup-item">
        Copy path
      </clipboard-copy>
    </div>
    <div id="blob-path" class="breadcrumb">
      <span class="repo-root js-repo-root"><span class="js-path-segment"><a data-pjax="true" href="/ARMmbed/Mbed-PSA-Services-Docs"><span>Mbed-PSA-Services-Docs</span></a></span></span><span class="separator">/</span><span class="js-path-segment"><a data-pjax="true" href="/ARMmbed/Mbed-PSA-Services-Docs/tree/master/secure-time"><span>secure-time</span></a></span><span class="separator">/</span><strong class="final-path">Secure_Time.md</strong>
    </div>
  </div>


  <include-fragment src="/ARMmbed/Mbed-PSA-Services-Docs/contributors/master/secure-time/Secure_Time.md" class="commit-tease commit-loader">
    <div>
      Fetching contributors&hellip;
    </div>

    <div class="commit-tease-contributors">
        <img alt="" class="loader-loading float-left" src="https://assets-cdn.github.com/images/spinners/octocat-spinner-32-EAF2F5.gif" width="16" height="16" />
      <span class="loader-error">Cannot retrieve contributors at this time</span>
    </div>
</include-fragment>


  <div class="file">
    <div class="file-header">
  <div class="file-actions">

    <div class="BtnGroup">
      <a id="raw-url" class="btn btn-sm BtnGroup-item" href="/ARMmbed/Mbed-PSA-Services-Docs/raw/master/secure-time/Secure_Time.md">Raw</a>
        <a class="btn btn-sm js-update-url-with-hash BtnGroup-item" data-hotkey="b" href="/ARMmbed/Mbed-PSA-Services-Docs/blame/master/secure-time/Secure_Time.md">Blame</a>
      <a rel="nofollow" class="btn btn-sm BtnGroup-item" href="/ARMmbed/Mbed-PSA-Services-Docs/commits/master/secure-time/Secure_Time.md">History</a>
    </div>

        <a class="btn-octicon tooltipped tooltipped-nw"
           href="https://desktop.github.com"
           aria-label="Open this file in GitHub Desktop"
           data-ga-click="Repository, open with desktop, type:windows">
            <svg class="octicon octicon-device-desktop" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M15 2H1c-.55 0-1 .45-1 1v9c0 .55.45 1 1 1h5.34c-.25.61-.86 1.39-2.34 2h8c-1.48-.61-2.09-1.39-2.34-2H15c.55 0 1-.45 1-1V3c0-.55-.45-1-1-1zm0 9H1V3h14v8z"/></svg>
        </a>

          <!-- '"` --><!-- </textarea></xmp> --></option></form><form class="inline-form js-update-url-with-hash" action="/ARMmbed/Mbed-PSA-Services-Docs/edit/master/secure-time/Secure_Time.md" accept-charset="UTF-8" method="post"><input name="utf8" type="hidden" value="&#x2713;" /><input type="hidden" name="authenticity_token" value="WptxIvNDR3p0GwpTuSfiSMhIxPGq2QdDmdxA6Jl4bhfoZMvukiAt4wv6QRsdqtK5/6SiK0eD+r4vyx1bdMLjDQ==" />
            <button class="btn-octicon tooltipped tooltipped-nw" type="submit"
              aria-label="Edit this file" data-hotkey="e" data-disable-with>
              <svg class="octicon octicon-pencil" viewBox="0 0 14 16" version="1.1" width="14" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M0 12v3h3l8-8-3-3-8 8zm3 2H1v-2h1v1h1v1zm10.3-9.3L12 6 9 3l1.3-1.3a.996.996 0 0 1 1.41 0l1.59 1.59c.39.39.39 1.02 0 1.41z"/></svg>
            </button>
</form>
        <!-- '"` --><!-- </textarea></xmp> --></option></form><form class="inline-form" action="/ARMmbed/Mbed-PSA-Services-Docs/delete/master/secure-time/Secure_Time.md" accept-charset="UTF-8" method="post"><input name="utf8" type="hidden" value="&#x2713;" /><input type="hidden" name="authenticity_token" value="jlq24Iz/iwJqE5A0LoRAZXmBVMEyR8mXEIyEUMWWtlL6nMcAE/cT8Q1PxrwH7k8J+5t0Gic9axNP0x6Am4fl6Q==" />
          <button class="btn-octicon btn-octicon-danger tooltipped tooltipped-nw" type="submit"
            aria-label="Delete this file" data-disable-with>
            <svg class="octicon octicon-trashcan" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M11 2H9c0-.55-.45-1-1-1H5c-.55 0-1 .45-1 1H2c-.55 0-1 .45-1 1v1c0 .55.45 1 1 1v9c0 .55.45 1 1 1h7c.55 0 1-.45 1-1V5c.55 0 1-.45 1-1V3c0-.55-.45-1-1-1zm-1 12H3V5h1v8h1V5h1v8h1V5h1v8h1V5h1v9zm1-10H2V3h9v1z"/></svg>
          </button>
</form>  </div>

  <div class="file-info">
      469 lines (364 sloc)
      <span class="file-info-divider"></span>
    23.4 KB
  </div>
</div>

    
  <div id="readme" class="readme blob instapaper_body">
    <article class="markdown-body entry-content" itemprop="text"><h1><a id="user-content-secure-time" class="anchor" aria-hidden="true" href="#secure-time"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Secure Time</h1>
<p>In IoT applications, a trusted source of time is needed to, among other things, ensure the confidentiality and integrity of network connections. This is largely due to the fact that X.509 certificates are used to establish a secure connection between the device and any services, and X.509 certificates have expiries that must be enforced with a required accuracy of up to one hour.</p>
<p>To protect against an attacker that might use an expired certificate to pretend to be a trusted web service, IoT devices need a mechanism for ensuring that they have an internal system time that is accurate to a specified fidelity.</p>
<p>This specification describes a Secure Time service, running in the Secure Processing Environment (SPE), that will not be able to be influenced by compromises to the Non-Secure Processing Environment (NSPE), and can thus be relied on to provide accurate comparisons against certificate expiries.</p>
<p>In case there is a permanent or semi-permanent connection to a trusted time source, Secure time can be initialized at each boot. This document does not cover such a use cases, instead it aims to provide a general solution based on Secure Storage, SPE and an arbitrary trusted time source which is capable of producing signed timestamps.</p>
<h2><a id="user-content-table-of-contents" class="anchor" aria-hidden="true" href="#table-of-contents"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Table of Contents:</h2>
<ul>
<li><a href="#terms-and-abbreviations">Terms and Abbreviations</a></li>
<li><a href="#high-level-design">High level design</a></li>
<li><a href="#requirements">Requirements</a></li>
<li><a href="#assumptions">Assumptions</a></li>
<li><a href="#implementation-notes">Implementation notes</a></li>
<li><a href="#limitations">Limitations</a></li>
<li><a href="#trusted-functions">Trusted Functions</a>
<ul>
<li><a href="#secure_time_set_trusted_init">secure_time_set_trusted_init()</a></li>
<li><a href="#secure_time_set_trusted_commit">secure_time_set_trusted_commit()</a></li>
<li><a href="#secure_time_set">secure_time_set()</a></li>
<li><a href="#secure_time_get">secure_time_get()</a></li>
<li><a href="#secure_time_set_public_key">secure_time_set_public_key()</a></li>
</ul>
</li>
<li><a href="#auxiliary-apis">Auxiliary APIs</a>
<ul>
<li><a href="#secure_time_get_cached">secure_time_get_cached()</a></li>
<li><a href="#secure_time_cache_clear">secure_time_cache_clear()</a></li>
<li><a href="#secure_time_get_public_key">secure_time_get_public_key()</a></li>
</ul>
</li>
<li><a href="#sequence-flows">Sequence flows</a>
<ul>
<li><a href="#set-secure-time-from-trusted-source-flow">Set secure time from trusted source flow</a></li>
<li><a href="#set-secure-time-from-arbitrary-server-flow">Set secure time from arbitrary server flow</a></li>
<li><a href="#get-secure-time-flow">Get secure time flow</a></li>
<li><a href="#get-cached-secure-time-flow">Get cached secure time flow</a></li>
<li><a href="#factory-time-secure-time-provisioning-flow">Factory Time secure time provisioning flow</a></li>
</ul>
</li>
</ul>
<h2><a id="user-content-terms-and-abbreviations" class="anchor" aria-hidden="true" href="#terms-and-abbreviations"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Terms and Abbreviations</h2>
<table>
<thead>
<tr>
<th>Term</th>
<th>Description</th>
</tr>
</thead>
<tbody>
<tr>
<td>SPE</td>
<td>Secure Processing Environment</td>
</tr>
<tr>
<td>NSPE</td>
<td>Non-Secure Processing Environment</td>
</tr>
<tr>
<td>ST</td>
<td>Secure Time</td>
</tr></tbody></table>
<h2><a id="user-content-high-level-design" class="anchor" aria-hidden="true" href="#high-level-design"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>High level design</h2>
<p>Trusted time is extracted from a signed blob in the following format:</p>
<pre lang="text"><code>  |---------- signed fields -------------------|
  v                                            v
  |---------|-----|----------------|-----------|---------|----|
  |timestamp|nonce|delegations_size|delegations|sign_size|sign|
  |---------|-----|----------------|-----------|---------|----|
       ^      ^      ^                ^          ^         ^
       |      |      |                |          |         |
       |      |      |                |          |         --- DER-encoded signature
       |      |      |                |          |              over the signed fields.
       |      |      |                |          |
       |      |      |                |          --- Size of the following
       |      |      |                |               signature, 16-bit unsigned
       |      |      |                |               integer in Little Endian format.
       |      |      |                |
       |      |      |                --- 0 or more delegation records.
       |      |      |
       |      |      --- Size of the following delegation records,
       |      |           16-bit unsigned integer in Little Endian format.
       |      |
       |      -------- 64-bit nonce generated in SPE.
       |
       ------  64-bit value of seconds since UNIX epoch in Little Endian format.
</code></pre>
<p>Blob content description:</p>
<ul>
<li>timestamp - 64-bit value of seconds since UNIX epoch in <strong>Little Endian</strong> format.</li>
<li>nonce - 64-bit nonce <strong>generated in SPE</strong> for validating time blob freshness.</li>
<li>delegations_size - size of following delegation records, 16-bit unsigned
integer in Little Endian format. 0 size means no delegations are provided.</li>
<li>delegations - 0 (delegations_size==0) or more delegation records for
supporting trust chains.</li>
<li>sign_size - 16-bit <strong>Little Endian</strong> size in bytes of the following
DER-encoded signature.</li>
<li>signature - DER-encoded signature over signed fields using either CA
(delegations_size==0) or delegation private key.</li>
</ul>
<p>Each delegation record consists of:</p>
<ul>
<li>key_len - 16-bit <strong>Little Endian</strong> size in bytes of the following DER-encoded
public key.</li>
<li>DER-encoded public key.</li>
<li>Signature size - 16-bit <strong>Little Endian</strong> size in bytes of the following
DER-encoded signature.</li>
<li>DER-encoded signature over key size and key fields.</li>
</ul>
<pre lang="text"><code>  |------------------ First delegation ---------|    |----------------- N-th delegation -------------|
  |                                             |    |                                               |
  |-- Signed fields -----|                      |    |-- Signed fields -----|                        |
  v                      v                      v    v                      v                        v
  |-----------|----------|-------------|--------| .. |-----------|----------|------------- |---------|
  |Key_size(1)|Pub_key(1)|Sign_size(CA)|Sign(CA)| .. |Key_size(N)|Pub_key(N)|Sign_size(N-1)|Sign(N-1)|
  |-----------|----------|-------------|--------| .. |-----------|----------|------------- |---------|
    ^          ^           ^             ^                                                        ^
    |          |           |             |                                                        |
    |          |           |             |             Signature using Nth-1 private key over   ---
    |          |           |             |              Nth public key &amp; size fields
    |          |           |             |
    |          |           |             --- DER-encoded signature over the signed
    |          |           |                  fields using CA private key.
    |          |           |
    |          |           --- Signature size - 16-bit value in Little Endian format.
    |          |
    |          --- First public key.
    |
    --- 16-bit value in Little Endian format.
</code></pre>
<p>In case no delegation records are present (delegations_size==0) - the time blob is signed using CA private key.</p>
<blockquote>
<p>CA public key expected to be available on the device via factory provisioning.</p>
</blockquote>
<p>A single delegation record is combined from the size of DER-encoded public key, DER-encoded public key,
size of DER-encoded signature and DER-encoded signature
over that public key and size fields using private key belonging to signing authority located downstream
on the trust chain. The signature is represented using signature size and signature data.</p>
<p>Delegation records must be processed from left to right order.
Time blob signature should be validated using CA public key in case no delegations are provided.
Alternatively, in cases when one or more delegation records are present, last (right most) public
key in the delegation chain must be used to verify time blob signature.</p>
<h2><a id="user-content-requirements" class="anchor" aria-hidden="true" href="#requirements"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Requirements</h2>
<p>A secure time must follow these requirements:</p>
<ol>
<li>Must be correct and should be accurate to the minute.</li>
<li>Unstoppable.</li>
<li>Time information must be saved to Secure-storage which is rollback-protected (including deletion protection) and authenticated.</li>
<li>Time data should be stored about <strong>at least</strong> once a day.
<ol>
<li>Due to flash wear level issue (about 10000 erase cycles), it should not be saved more (on average) than once a day.</li>
</ol>
</li>
<li>Must support trusted and arbitrary (non-trusted) time sources:
<ol>
<li>Non-trusted time source can move time forward.</li>
<li>Non-trusted time source can move time backward only slightly. Up to
3 minutes per day or 1 second per 8 minutes.
This is used for natural clock drift adjustment.</li>
<li>Trusted time source can move time forward and backward with no restrictions.</li>
</ol>
</li>
<li>For Real Time Clock (RTC) to be used as a trusted time source it must be:
<ol>
<li>Battery backed or initialized using other trusted time source at boot.</li>
<li>Tamper proof evidence according to the threat model.</li>
<li>Settable (including reset) only from secure execution environment.</li>
</ol>
</li>
<li>Get-Time must return zero until it is set to a secure time.</li>
<li>Time should be stored as a 64-bit value of seconds since UNIX epoch.</li>
<li>Must prevent Replay attacks from Trusted time source.</li>
<li>Certain key events can trigger time data to be stored. E.g. checkpoint for a rollback</li>
</ol>
<h2><a id="user-content-assumptions" class="anchor" aria-hidden="true" href="#assumptions"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Assumptions</h2>
<ol>
<li>MCU boot sequence includes a secure boot.</li>
<li>Application/OS code will force Secure Time updates from NSPE at least once a day.</li>
<li>Secure Time mechanism will be provisioned either at the factory floor or during build time using hardcoded values.</li>
<li>Setting time using trusted time source is assumed to occur only on following events:
<ul>
<li>Initial connection.</li>
<li>Change of ownership.</li>
<li>Error recovery phases.</li>
</ul>
</li>
</ol>
<h2><a id="user-content-implementation-notes" class="anchor" aria-hidden="true" href="#implementation-notes"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Implementation notes</h2>
<ol>
<li>
<p>Time saved to Secure-storage may not be encrypted.</p>
</li>
<li>
<p>The delta between the actual time (UTC/GMT) and the CPU tick count may
be cached in RAM to increase efficiency. There should be 2 delta
values like this, one in NSPE and another in SPE as their clocks may
differ. This also allows for more efficient
<a href="#secure_time_get_cached">secure_time_get_cached()</a>.</p>
<blockquote>
<p>In case CPU ticks count is only 32 bits wide, then it should be pragmatically extended to 64 bits wide.</p>
</blockquote>
</li>
<li>
<p>As the trusted time blobs are available in NSPE, a malicious code might attempt to perform Replay Attacks
on ST mechanism by reusing one of the valid trusted time blobs again and again.
To mitigate this potential threat, the Secure Time mechanism must offer a nonce generation mechanism.
This nonce can later be verified during set secure time operation and invalidated at the end.
So, a Replay attack with the same blob will fail as the nonce is not valid anymore.</p>
</li>
<li>
<p>The nonce is also used to insure trusted time signed blob freshness.
The possible threat is that an attacker can obtain a valid trusted time blob before it is received by the device. The attacker keeps this blob for a long period of time. Later the attacker might attempt to inject this trusted time blob to the device. By doing this he will be able to effectively move time backwards to the time of trusted time blob generation.
To mitigate this potential threat, the Secure Time mechanism must define a timeout value for nonce invalidation, i.e. the maximum time a nonce is valid after its' generation.
So, If the blob will be injected after the timeout period it will be ignored because the nonce is not valid anymore.</p>
</li>
</ol>
<h2><a id="user-content-limitations" class="anchor" aria-hidden="true" href="#limitations"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Limitations</h2>
<ol>
<li>Secure time mechanism only provides trusted time service for certificate and token validations.</li>
<li>Secure time updates are initiated voluntarily from NSPE.</li>
<li>Secure Time mechanism does not provide <em>sleep at least</em> functionality for protecting against brute force attempts.
e.g. sleep no less than <code>n</code> seconds after a failed authentication attempt.</li>
<li>Secure Time mechanism may return incorrect time value after long shutdown or deep sleep, until
it will be updated from NSPE.</li>
</ol>
<h2><a id="user-content-trusted-functions" class="anchor" aria-hidden="true" href="#trusted-functions"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Trusted Functions</h2>
<h3><a id="user-content-secure_time_set_trusted_init" class="anchor" aria-hidden="true" href="#secure_time_set_trusted_init"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_set_trusted_init()</h3>
<p>Initialize Secure Set Trusted time sequence.
Generate 64-bit nonce in SPE for verifing trusted time blob freshness received as a part of
<a href="#secure_time_set_trusted_commit">secure_time_set_trusted_commit()</a> API call.</p>
<ol>
<li>Must be a Trusted Function available from NSPE.</li>
<li>Generate nonce.</li>
<li>Preserve single last generated nonce for future validation during
<a href="#secure_time_set_trusted_commit">secure_time_set_trusted_commit()</a> API call.</li>
<li>Calling this function more than once will invalidate previously generated nonce.</li>
</ol>
<div class="highlight highlight-source-c"><pre><span class="pl-c1">int32_t</span> <span class="pl-en">secure_time_set_trusted_init</span>(<span class="pl-c1">uint64_t</span> *nonce);</pre></div>
<p>Returns 0 in case of success. Otherwise returns a specific error code.</p>
<h3><a id="user-content-secure_time_set_trusted_commit" class="anchor" aria-hidden="true" href="#secure_time_set_trusted_commit"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_set_trusted_commit()</h3>
<p>Sets the time from a trusted time source, e.g. a bootstrap server. The time is encapsulated inside a signed blob, which can be verified only in SPE.</p>
<ol>
<li>Must be a Trusted Function available from NSPE.</li>
<li>It is expected that <a href="#secure_time_set_trusted_init">secure_time_set_trusted_init()</a> will be called prior to this call. A missing SPE nonce is considered as a fatal programming error.</li>
<li>Can move time backwards with no limitation.</li>
<li>Set both RTC and Secure-Storage.</li>
<li>Pointer to buffer provided to this function must point to the memory accessible by the caller.</li>
<li>Verify trusted time blob freshness/authenticity.</li>
<li>If nonce is not valid the call should be ignored.</li>
<li>Must check if nonce invalidation timeout expired, in this case, nonce should be invalidated and call should be ignored.</li>
<li>Nonce should be invalidate after successful operation.</li>
</ol>
<div class="highlight highlight-source-c"><pre><span class="pl-c1">int32_t</span> <span class="pl-en">secure_time_set_trusted_commit</span>(
    <span class="pl-k">const</span> <span class="pl-k">void</span>* blob,  <span class="pl-c"><span class="pl-c">//</span> trusted time blob</span>
    <span class="pl-c1">size_t</span> blob_size,  <span class="pl-c"><span class="pl-c">//</span> trusted time blob size in bytes</span>
    );</pre></div>
<p>Returns 0 in case of success. Otherwise returns a specific error code.</p>
<h3><a id="user-content-secure_time_set" class="anchor" aria-hidden="true" href="#secure_time_set"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_set()</h3>
<p>Sets the time from an arbitrary time source, e.g. any server, GPS, etc. Can be used to compensate clock jitter.</p>
<ol>
<li>Must be a Trusted Function available from NSPE.</li>
<li>Allows to move time forward.</li>
<li>Can move time backwards up to 3 minutes a day or equivalent.</li>
</ol>
<div class="highlight highlight-source-c"><pre><span class="pl-c1">int32_t</span> <span class="pl-en">secure_time_set</span>(<span class="pl-c1">uint64_t</span> timestamp);</pre></div>
<p>Returns 0 in case of success. Otherwise returns a specific error code.</p>
<h3><a id="user-content-secure_time_get" class="anchor" aria-hidden="true" href="#secure_time_get"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_get()</h3>
<p>Retrieves current Secure Time.</p>
<ol>
<li>Must be a Trusted Function available from NSPE.</li>
<li>Value is the SPE delta plus current SPE tick counter.</li>
<li><code>secure_time_set_*</code> functions must update the SPE delta value: <code>new_delta = new_time – spe_tick_count</code>.</li>
<li>Zero value is returned in case of error or if any <code>secure_time_set_*()</code> was not called yet.</li>
</ol>
<div class="highlight highlight-source-c"><pre><span class="pl-c1">uint64_t</span> <span class="pl-en">secure_time_get</span>(<span class="pl-k">void</span>);</pre></div>
<p>Returns current Secure Time value as seconds since UNIX epoch or 0.</p>
<h3><a id="user-content-secure_time_set_public_key" class="anchor" aria-hidden="true" href="#secure_time_set_public_key"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_set_public_key()</h3>
<p>Stores a public key to secure-storage.</p>
<ol>
<li>Must be a Trusted Function available <strong>ONLY</strong> from <strong>SPE</strong>.</li>
<li>Must be able to be called <strong>ONLY</strong> when chip is in factory provisioning state.</li>
<li>Key is an asymmetric public key used for signature verification (ECC 256 Nist P Curves or alternative strength according to NIST key strength convention).</li>
<li>Has a default implementation but can be implemented by the user, in this case
<a href="#secure_time_get_public_key">secure_time_get_public_key()</a> must also be implemented.</li>
</ol>
<div class="highlight highlight-source-c"><pre><span class="pl-c1">int32_t</span> <span class="pl-en">secure_time_set_public_key</span>(<span class="pl-k">const</span> <span class="pl-k">void</span>* pubkey, <span class="pl-c1">size_t</span> key_size);</pre></div>
<p>Returns 0 in case of success. Otherwise returns a specific error code.</p>
<h2><a id="user-content-auxiliary-apis" class="anchor" aria-hidden="true" href="#auxiliary-apis"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Auxiliary APIs</h2>
<h3><a id="user-content-secure_time_get_cached" class="anchor" aria-hidden="true" href="#secure_time_get_cached"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_get_cached()</h3>
<p>This function is a fast implementation of get-time, used mainly for logging, tracing, etc.
Returns the time based on cached value stored in NSPE. It should be faster than calling [secure_time_get()][#secure_time_get]</p>
<ol>
<li>Located only in NSPE.</li>
<li>Returns the NSPE delta cached value plus current NSPE tick counter.</li>
<li>If NSPE delta is zero, calls <a href="#secure_time_get">secure_time_get()</a>, calculates the delta and save it in NSPE: <code>new_delta = secure_time – nspe_tick_count</code>.</li>
</ol>
<div class="highlight highlight-source-c"><pre><span class="pl-c1">uint64_t</span> <span class="pl-en">secure_time_get_cached</span>(<span class="pl-k">void</span>);</pre></div>
<p>Returns current non-secure time value as seconds since UNIX epoch.</p>
<h3><a id="user-content-secure_time_cache_clear" class="anchor" aria-hidden="true" href="#secure_time_cache_clear"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_cache_clear()</h3>
<p>A helper function (referenced in the sequence diagrams below). This function is not part of the API but helps to demonstrate the flow.</p>
<ol>
<li>Should be called whenever setting the time.</li>
<li>Zeroes the NSPE delta value in RAM.</li>
<li>Forcing NSPE to call <a href="#secure_time_get">secure_time_get()</a> to be called upon next <a href="#secure_time_get_cached">secure_time_get_cached()</a> call.</li>
</ol>
<div class="highlight highlight-source-c"><pre><span class="pl-k">void</span> <span class="pl-en">secure_time_cache_clear</span>(<span class="pl-k">void</span>);</pre></div>
<h3><a id="user-content-secure_time_get_public_key" class="anchor" aria-hidden="true" href="#secure_time_get_public_key"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_get_public_key()</h3>
<p>Retrieves the public key which was written to storage in <a href="#secure_time_set_public_key">secure_time_set_public_key()</a>.</p>
<ol>
<li>Function available in SPE</li>
<li>Used by <a href="#secure_time_set_trusted_commit">secure_time_set_trusted_commit()</a> implementation.</li>
<li>Has a default implementation but can be implemented by the user, in this case
<a href="#secure_time_set_public_key">secure_time_set_public_key()</a> must also be implemented.</li>
</ol>
<div class="highlight highlight-source-c"><pre><span class="pl-c1">int32_t</span> <span class="pl-en">secure_time_get_public_key</span>(<span class="pl-c1">uint8_t</span> *pubkey, <span class="pl-c1">size_t</span> size, <span class="pl-c1">size_t</span> *actual_size);</pre></div>
<p>Returns 0 in case of success. Otherwise returns a specific error code.</p>
<h2><a id="user-content-sequence-flows" class="anchor" aria-hidden="true" href="#sequence-flows"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Sequence flows</h2>
<h3><a id="user-content-set-secure-time-from-trusted-source-flow" class="anchor" aria-hidden="true" href="#set-secure-time-from-trusted-source-flow"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Set secure time from trusted source flow</h3>
<h4><a id="user-content-assumptions-1" class="anchor" aria-hidden="true" href="#assumptions-1"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Assumptions</h4>
<ol>
<li>Secure Storage exists.</li>
<li>Trusted time schema and public key are available (provisioning or build time).</li>
</ol>
<h4><a id="user-content-steps" class="anchor" aria-hidden="true" href="#steps"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Steps</h4>
<ol>
<li>TLS client calls NSPE Secure Time lib for generating SPE nonce.</li>
<li>NSPE Secure Time lib invokes PSA IPC <code>psa_call()</code> API.</li>
<li>SPM dispatches the IPC message to the appropriate trusted function implementation - secure_time_set_trusted_init().</li>
<li>Trusted function generates the nonce and returns it to the caller.</li>
<li>SPM returns the nonce to the caller Secure Time lib.</li>
<li>Secure Time lib returns the nonce to the TLS client</li>
<li>TLS send secure time request with the nonce to the time server</li>
<li>Time server returns secure time blob</li>
<li>TLS client calls <a href="#secure_time_set_trusted_commit">secure_time_set_trusted_commit()</a> API with the time blob.</li>
<li>NSPE Secure Time lib invokes PSA IPC <code>psa_call()</code> API.</li>
<li>SPM dispatches the IPC message to the appropriate trusted function implementation - <a href="#secure_time_set_trusted_commit-spe-library-implementation-steps">secure_time_set_trusted_commit()</a>.</li>
<li>Return to NSPE context with status.</li>
<li>SPM returns the status to the caller NSPE Secure Time lib.</li>
<li>NSPE Secure Time lib call <a href="#secure_time_cache_clear">secure_time_cache_clear()</a> to reset the NSPE delta value.</li>
<li>NSPE Secure Time lib returns the status to the TLS client.</li>
<li>TLS client continue handshake with trusted server if status is OK.</li>
</ol>
<p><a target="_blank" rel="noopener noreferrer" href="/ARMmbed/Mbed-PSA-Services-Docs/blob/master/secure-time/uml/set_secure_time_trusted.png"><img src="/ARMmbed/Mbed-PSA-Services-Docs/raw/master/secure-time/uml/set_secure_time_trusted.png" alt="set_secure_time_trusted_uml" style="max-width:100%;"></a></p>
<h5><a id="user-content-secure_time_set_trusted_commit-spe-library-implementation-steps" class="anchor" aria-hidden="true" href="#secure_time_set_trusted_commit-spe-library-implementation-steps"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_set_trusted_commit() SPE library implementation steps</h5>
<ol>
<li>Read the CA verification public key from secure storage.</li>
<li>For each delegation record in secure time blob verify signature.</li>
<li>Register delegation key.</li>
<li>Verify time blob signature using CA or delegation verification public key.</li>
<li>Extract the nonce from the blob and verify its' correctness and freshness.
In case the the nonce is different than the last generated nonce or is too old, the call is ignored.</li>
<li>Extract the new time value from the blob according to the schema.</li>
<li>Get current RTC time.</li>
<li>Set RTC with new time if it is around 1-2 minutes forward/backward than current RTC time.</li>
<li>Read the current stored time from secure storage.</li>
<li>If new time is less than 1 day forward or less than 1-2 minutes backwards do not update secure storage.
Write the new time to secure storage entry of last backwards time.</li>
<li>Write the new time to secure storage entry of current stored time.</li>
<li>Update the SPE delta value as the new time minus current SPE tick count.</li>
<li>Invalidate nonce.</li>
<li>Return status to SPM.</li>
</ol>
<p><a target="_blank" rel="noopener noreferrer" href="/ARMmbed/Mbed-PSA-Services-Docs/blob/master/secure-time/uml/secure_time_set_trusted_impl.png"><img src="/ARMmbed/Mbed-PSA-Services-Docs/raw/master/secure-time/uml/secure_time_set_trusted_impl.png" alt="secure_time_set_trusted_impl_uml" style="max-width:100%;"></a></p>
<h3><a id="user-content-set-secure-time-from-arbitrary-server-flow" class="anchor" aria-hidden="true" href="#set-secure-time-from-arbitrary-server-flow"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Set secure time from arbitrary server flow</h3>
<h4><a id="user-content-assumptions-2" class="anchor" aria-hidden="true" href="#assumptions-2"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Assumptions</h4>
<ol>
<li>Secure Storage exists.</li>
</ol>
<h4><a id="user-content-steps-1" class="anchor" aria-hidden="true" href="#steps-1"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Steps</h4>
<ol>
<li>TLS client initiates a TLS handshake with an arbitrary server.</li>
<li>TLS server communicates handshake session messages with TLS client.</li>
<li>TLS client extracts the server's time from the server messages.</li>
<li>TLS client calls <a href="#secure_time_set">secure_time_set()</a> API with the servers' time as argument.</li>
<li>NSPE Secure Time lib invokes PSA IPC <code>psa_call()</code> API.</li>
<li>SPM dispatches the IPC message to the appropriate trusted function implementation - <a href="#secure_time_set-spe-library-implementation-steps">secure_time_set()</a>.</li>
<li>Return to NSPE context with status.</li>
<li>SPM returns the status to the caller NSPE Secure Time lib.</li>
<li>NSPE Secure Time lib call <a href="#secure_time_cache_clear">secure_time_cache_clear()</a> to reset the NSPE delta value.</li>
<li>NSPE Secure Time lib returns the status to the TLS client.</li>
<li>TLS client continue handshake with trusted server if status is OK.</li>
</ol>
<p><a target="_blank" rel="noopener noreferrer" href="/ARMmbed/Mbed-PSA-Services-Docs/blob/master/secure-time/uml/set_secure_time.png"><img src="/ARMmbed/Mbed-PSA-Services-Docs/raw/master/secure-time/uml/set_secure_time.png" alt="set_secure_time_uml" style="max-width:100%;"></a></p>
<h5><a id="user-content-secure_time_set-spe-library-implementation-steps" class="anchor" aria-hidden="true" href="#secure_time_set-spe-library-implementation-steps"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>secure_time_set() SPE library implementation steps</h5>
<ol>
<li>Get the current time in the device by adding the SPE delta to the current SPE tick count.</li>
<li>Update the SPE delta value as the new time minus current SPE tick count.</li>
<li>Set RTC with new time if it is around 1-2 minutes forward/backward than current time.</li>
<li>Write new time to secure storage entry of current stored time if <code>(new_time - current_time)</code> is more than 1 day forward.</li>
<li>Read last backwards time (last time the time moved backwards) from secure storage.
Allow to set the time backwards only up to 3 minutes per day between last backwards time and new_time.
last backwards time can be set by this flow or unconditionally by <a href="#secure_time_set_trusted_commit">secure_time_set_trusted_commit()</a>.
The motivation to allow this small change backwards is to compensate for jitter caused by long-time idle periods.</li>
<li>Update the SPE delta value as the new time minus current SPE tick count.</li>
<li>Write the new time to secure storage entry of current time.</li>
<li>Write the new time to secure storage entry of last backwards time.</li>
<li>Read the current stored time from secure storage.</li>
<li>Write the new time to secure storage entry of current time if new time is more than around 5-6 days forward than stored time.</li>
<li>Return status to SPM.</li>
</ol>
<p><a target="_blank" rel="noopener noreferrer" href="/ARMmbed/Mbed-PSA-Services-Docs/blob/master/secure-time/uml/secure_time_set_impl.png"><img src="/ARMmbed/Mbed-PSA-Services-Docs/raw/master/secure-time/uml/secure_time_set_impl.png" alt="secure_time_set_impl_uml" style="max-width:100%;"></a></p>
<h3><a id="user-content-get-secure-time-flow" class="anchor" aria-hidden="true" href="#get-secure-time-flow"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Get secure time flow</h3>
<p>Steps:</p>
<ol>
<li>NSPE application calls the <a href="#secure_time_get">secure_time_get()</a> secure function and blocks.</li>
<li>Secure Time lib invokes PSA IPC <code>psa_call()</code> API.</li>
<li>SPM routes the IPC message to the appropriate secure function implementation
<a href="#secure_time_get">secure_time_get()</a>.</li>
<li>Trusted partition calculates the secure time by adding the SPE delta and the SPE tick count.</li>
<li>Trusted partition returns the current secure time.</li>
<li>SPM copies the secure time value to the NSPE response buffer.</li>
<li>Return status to NSPE, NSPE response buffer now contains the secure time.</li>
<li>Return time to the application.</li>
</ol>
<p><a target="_blank" rel="noopener noreferrer" href="/ARMmbed/Mbed-PSA-Services-Docs/blob/master/secure-time/uml/get_secure_time.png"><img src="/ARMmbed/Mbed-PSA-Services-Docs/raw/master/secure-time/uml/get_secure_time.png" alt="get_secure_time_uml" style="max-width:100%;"></a></p>
<h3><a id="user-content-get-cached-secure-time-flow" class="anchor" aria-hidden="true" href="#get-cached-secure-time-flow"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Get cached secure time flow</h3>
<p>Steps:</p>
<ol>
<li>NSPE application calls <a href="#secure_time_get_cached">secure_time_get_cached()</a></li>
<li>If NSPE delta is 0, Secure Time lib invokes <code>psa_call()</code> PSA IPC API. SPM Core dispatches
the call in the same manner as described in <a href="#get-secure-time-flow">Get secure time flow</a>.</li>
<li>NSPE cached delta is updated to the sum of SPE delta and the current NSPE tick count.</li>
<li>Return the calculated time to the caller.</li>
</ol>
<p><a target="_blank" rel="noopener noreferrer" href="/ARMmbed/Mbed-PSA-Services-Docs/blob/master/secure-time/uml/get_cached_secure_time.png"><img src="/ARMmbed/Mbed-PSA-Services-Docs/raw/master/secure-time/uml/get_cached_secure_time.png" alt="get_cached_secure_time_uml" style="max-width:100%;"></a></p>
<h3><a id="user-content-factory-time-secure-time-provisioning-flow" class="anchor" aria-hidden="true" href="#factory-time-secure-time-provisioning-flow"><svg class="octicon octicon-link" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M4 9h1v1H4c-1.5 0-3-1.69-3-3.5S2.55 3 4 3h4c1.45 0 3 1.69 3 3.5 0 1.41-.91 2.72-2 3.25V8.59c.58-.45 1-1.27 1-2.09C10 5.22 8.98 4 8 4H4c-.98 0-2 1.22-2 2.5S3 9 4 9zm9-3h-1v1h1c1 0 2 1.22 2 2.5S13.98 12 13 12H9c-.98 0-2-1.22-2-2.5 0-.83.42-1.64 1-2.09V6.25c-1.09.53-2 1.84-2 3.25C6 11.31 7.55 13 9 13h4c1.45 0 3-1.69 3-3.5S14.5 6 13 6z"></path></svg></a>Factory Time secure time provisioning flow</h3>
<p>Assumptions:</p>
<ol>
<li>Secure Storage exists.</li>
</ol>
<p>Steps:</p>
<ol>
<li>NSPE Factory tool initiates provisioning flow by calling PSA IPC API.</li>
<li>SPM dispatches the call to Factory tool Partition.</li>
<li>Factory tool partition invokes PSA IPC API to store the schema.</li>
<li>SPM dispatches the IPC message to the appropriate trusted function implementation - <a href="#secure_time_set_public_key">secure_time_set_public_key()</a>.</li>
<li>Trusted partition writes the public key to secure storage.</li>
<li>Trusted partition returns status to SPM.</li>
<li>SPM returns to Factory tool Partition context with status.</li>
<li>Factory tool Partition continue with other provisioning tasks.</li>
<li>Trusted partition returns status to SPM.</li>
<li>SPM returns the status to the caller NSPE Factory tool.</li>
</ol>
<p><a target="_blank" rel="noopener noreferrer" href="/ARMmbed/Mbed-PSA-Services-Docs/blob/master/secure-time/uml/provision_secure_time_data.png"><img src="/ARMmbed/Mbed-PSA-Services-Docs/raw/master/secure-time/uml/provision_secure_time_data.png" alt="provision_secure_time_data_uml" style="max-width:100%;"></a></p>
<hr>
<p><em>Copyright (c) 2018, Arm Limited. All rights reserved.</em></p>
</article>
  </div>

  </div>

  <details class="details-reset details-overlay details-overlay-dark">
    <summary data-hotkey="l" aria-label="Jump to line"></summary>
    <details-dialog class="Box Box--overlay d-flex flex-column anim-fade-in fast linejump" aria-label="Jump to line">
      <!-- '"` --><!-- </textarea></xmp> --></option></form><form class="js-jump-to-line-form Box-body d-flex" action="" accept-charset="UTF-8" method="get"><input name="utf8" type="hidden" value="&#x2713;" />
        <input class="form-control flex-auto mr-3 linejump-input js-jump-to-line-field" type="text" placeholder="Jump to line&hellip;" aria-label="Jump to line" autofocus>
        <button type="submit" class="btn" data-close-dialog>Go</button>
</form>    </details-dialog>
  </details>


  </div>
  <div class="modal-backdrop js-touch-events"></div>
</div>

    </div>
  </div>

  </div>

        
<div class="footer container-lg px-3" role="contentinfo">
  <div class="position-relative d-flex flex-justify-between pt-6 pb-2 mt-6 f6 text-gray border-top border-gray-light ">
    <ul class="list-style-none d-flex flex-wrap ">
      <li class="mr-3">&copy; 2018 <span title="0.28184s from unicorn-1297534178-94dw8">GitHub</span>, Inc.</li>
        <li class="mr-3"><a data-ga-click="Footer, go to terms, text:terms" href="https://github.com/site/terms">Terms</a></li>
        <li class="mr-3"><a data-ga-click="Footer, go to privacy, text:privacy" href="https://github.com/site/privacy">Privacy</a></li>
        <li class="mr-3"><a href="https://help.github.com/articles/github-security/" data-ga-click="Footer, go to security, text:security">Security</a></li>
        <li class="mr-3"><a href="https://status.github.com/" data-ga-click="Footer, go to status, text:status">Status</a></li>
        <li><a data-ga-click="Footer, go to help, text:help" href="https://help.github.com">Help</a></li>
    </ul>

    <a aria-label="Homepage" title="GitHub" class="footer-octicon mr-lg-4" href="https://github.com">
      <svg height="24" class="octicon octicon-mark-github" viewBox="0 0 16 16" version="1.1" width="24" aria-hidden="true"><path fill-rule="evenodd" d="M8 0C3.58 0 0 3.58 0 8c0 3.54 2.29 6.53 5.47 7.59.4.07.55-.17.55-.38 0-.19-.01-.82-.01-1.49-2.01.37-2.53-.49-2.69-.94-.09-.23-.48-.94-.82-1.13-.28-.15-.68-.52-.01-.53.63-.01 1.08.58 1.23.82.72 1.21 1.87.87 2.33.66.07-.52.28-.87.51-1.07-1.78-.2-3.64-.89-3.64-3.95 0-.87.31-1.59.82-2.15-.08-.2-.36-1.02.08-2.12 0 0 .67-.21 2.2.82.64-.18 1.32-.27 2-.27.68 0 1.36.09 2 .27 1.53-1.04 2.2-.82 2.2-.82.44 1.1.16 1.92.08 2.12.51.56.82 1.27.82 2.15 0 3.07-1.87 3.75-3.65 3.95.29.25.54.73.54 1.48 0 1.07-.01 1.93-.01 2.2 0 .21.15.46.55.38A8.013 8.013 0 0 0 16 8c0-4.42-3.58-8-8-8z"/></svg>
</a>
   <ul class="list-style-none d-flex flex-wrap ">
        <li class="mr-3"><a data-ga-click="Footer, go to contact, text:contact" href="https://github.com/contact">Contact GitHub</a></li>
        <li class="mr-3"><a href="https://github.com/pricing" data-ga-click="Footer, go to Pricing, text:Pricing">Pricing</a></li>
      <li class="mr-3"><a href="https://developer.github.com" data-ga-click="Footer, go to api, text:api">API</a></li>
      <li class="mr-3"><a href="https://training.github.com" data-ga-click="Footer, go to training, text:training">Training</a></li>
        <li class="mr-3"><a href="https://blog.github.com" data-ga-click="Footer, go to blog, text:blog">Blog</a></li>
        <li><a data-ga-click="Footer, go to about, text:about" href="https://github.com/about">About</a></li>

    </ul>
  </div>
  <div class="d-flex flex-justify-center pb-6">
    <span class="f6 text-gray-light"></span>
  </div>
</div>



  <div id="ajax-error-message" class="ajax-error-message flash flash-error">
    <svg class="octicon octicon-alert" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M8.893 1.5c-.183-.31-.52-.5-.887-.5s-.703.19-.886.5L.138 13.499a.98.98 0 0 0 0 1.001c.193.31.53.501.886.501h13.964c.367 0 .704-.19.877-.5a1.03 1.03 0 0 0 .01-1.002L8.893 1.5zm.133 11.497H6.987v-2.003h2.039v2.003zm0-3.004H6.987V5.987h2.039v4.006z"/></svg>
    <button type="button" class="flash-close js-ajax-error-dismiss" aria-label="Dismiss error">
      <svg class="octicon octicon-x" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M7.48 8l3.75 3.75-1.48 1.48L6 9.48l-3.75 3.75-1.48-1.48L4.52 8 .77 4.25l1.48-1.48L6 6.52l3.75-3.75 1.48 1.48L7.48 8z"/></svg>
    </button>
    You can’t perform that action at this time.
  </div>


    
    <script crossorigin="anonymous" integrity="sha512-tHK+lUGou37c8/ZQ6Sr7TQrOQeIbfzdK7ihgJ8a2IqCeHP5jTA71hcRhrFMPbii4AnvUE4j80zXSU3U79ryzvg==" type="application/javascript" src="https://assets-cdn.github.com/assets/frameworks-a8e0d8b0cc36be6ad32a6595327c9d01.js"></script>
    
    <script crossorigin="anonymous" async="async" integrity="sha512-sv9bi4LCVyjjJ1/n5mInYH/MVuYY6BhhzVA+yujtQi32tOquIJaZvvFab6tUV+qKAASGyGOTFkLaFxQsj8KxlA==" type="application/javascript" src="https://assets-cdn.github.com/assets/github-2dfc1dd63dafc55f566f88e70a3e1d5c.js"></script>
    
    
    
  <div class="js-stale-session-flash stale-session-flash flash flash-warn flash-banner d-none">
    <svg class="octicon octicon-alert" viewBox="0 0 16 16" version="1.1" width="16" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M8.893 1.5c-.183-.31-.52-.5-.887-.5s-.703.19-.886.5L.138 13.499a.98.98 0 0 0 0 1.001c.193.31.53.501.886.501h13.964c.367 0 .704-.19.877-.5a1.03 1.03 0 0 0 .01-1.002L8.893 1.5zm.133 11.497H6.987v-2.003h2.039v2.003zm0-3.004H6.987V5.987h2.039v4.006z"/></svg>
    <span class="signed-in-tab-flash">You signed in with another tab or window. <a href="">Reload</a> to refresh your session.</span>
    <span class="signed-out-tab-flash">You signed out in another tab or window. <a href="">Reload</a> to refresh your session.</span>
  </div>
  <div class="facebox" id="facebox" style="display:none;">
  <div class="facebox-popup">
    <div class="facebox-content" role="dialog" aria-labelledby="facebox-header" aria-describedby="facebox-description">
    </div>
    <button type="button" class="facebox-close js-facebox-close" aria-label="Close modal">
      <svg class="octicon octicon-x" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M7.48 8l3.75 3.75-1.48 1.48L6 9.48l-3.75 3.75-1.48-1.48L4.52 8 .77 4.25l1.48-1.48L6 6.52l3.75-3.75 1.48 1.48L7.48 8z"/></svg>
    </button>
  </div>
</div>

  <template id="site-details-dialog">
  <details class="details-reset details-overlay details-overlay-dark lh-default text-gray-dark" open>
    <summary aria-haspopup="dialog" aria-label="Close dialog"></summary>
    <details-dialog class="Box Box--overlay d-flex flex-column anim-fade-in fast">
      <button class="m-3 btn-octicon position-absolute right-0 top-0" type="button" aria-label="Close dialog" data-close-dialog>
        <svg class="octicon octicon-x" viewBox="0 0 12 16" version="1.1" width="12" height="16" aria-hidden="true"><path fill-rule="evenodd" d="M7.48 8l3.75 3.75-1.48 1.48L6 9.48l-3.75 3.75-1.48-1.48L4.52 8 .77 4.25l1.48-1.48L6 6.52l3.75-3.75 1.48 1.48L7.48 8z"/></svg>
      </button>
      <div class="octocat-spinner my-6 js-details-dialog-spinner"></div>
    </details-dialog>
  </details>
</template>

  <div class="Popover js-hovercard-content position-absolute" style="display: none; outline: none;" tabindex="0">
  <div class="Popover-message Popover-message--bottom-left Popover-message--large Box box-shadow-large" style="width:360px;">
  </div>
</div>

<div id="hovercard-aria-description" class="sr-only">
  Press h to open a hovercard with more details.
</div>


  </body>
</html>

